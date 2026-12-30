// SDL_GPU backend shaders for the Render translator's draw batches
// (port/render/gs_gpu.c). They redo, per fragment, what the CPU reference
// backend (gs_ref.c) does in shade(): colour and texture arithmetic in GS
// units, the texture function, fog, the alpha test and the destination alpha
// test. Blending, the depth test and the colour mask are fixed-function state.
//
// Compiled ahead of time by compile_shaders.py into gs_gpu_shaders.h. Register
// spaces follow SDL_CreateGPUShader's rules for DXIL: vertex uniforms in
// space1, fragment textures and samplers in space2, fragment uniforms in
// space3.
//
// Colour targets store RGB as GS value / 255 and alpha as min(A, 0x80) / 0x80,
// so a target's alpha is directly the blend factor A / 128 (see gs_gpu_map.h).

// ---- vertex shader: gs_gpu_vertex -> clip space ----

cbuffer VertexUniforms : register(b0, space1)
{
    float4 target_size; // width, height in pixels
};

struct VSInput {
    float3 pos : TEXCOORD0;    // pixels (+0.5, see gs_gpu_vertices), depth in [0, 1]
    float3 stq : TEXCOORD1;
    uint4 colour : TEXCOORD2;  // GS units
    uint4 fog : TEXCOORD3;     // x: FOG
};

struct VSOutput {
    float4 pos : SV_Position;
    float4 colour : TEXCOORD0;
    float3 stq : TEXCOORD1;
    float fog : TEXCOORD2;
};

VSOutput vs_main(VSInput v)
{
    VSOutput o;
    o.pos = float4(v.pos.x / target_size.x * 2.0 - 1.0, 1.0 - v.pos.y / target_size.y * 2.0, v.pos.z, 1.0);
    o.colour = float4(v.colour);
    o.stq = v.stq;
    o.fog = float(v.fog.x);
    return o;
}

// ---- fragment shader ----

Texture2D<float4> tex : register(t0, space2);
Texture2D<float4> snapshot : register(t1, space2); // the target as it was before this batch (DATE)
SamplerState tex_sampler : register(s0, space2);
SamplerState snapshot_sampler : register(s1, space2);

// Layout: struct gs_gpu_frag in gs_gpu_map.h.
cbuffer FragmentUniforms : register(b0, space3)
{
    uint4 u_tex;    // width, height, wms, wmt
    uint4 u_region; // minu, maxu, minv, maxv
    uint4 u_func;   // flags, tfx, atest, aref
    uint4 u_misc;   // select, fogcol, texa (ta0 | ta1 << 8 | aem << 16), target kind
    uint4 u_blend;  // floor bias (GS_GPU_BIAS_* in gs_gpu_map.h), FIX
};

#define F_TME 1u
#define F_TCC 2u
#define F_FGE 4u
#define F_BILINEAR 8u
#define F_FROM_TARGET 16u
#define F_FBA 32u
#define F_QUANT_RGB 64u
#define F_QUANT_A 128u
#define F_DATE 256u
#define F_DATM 512u
#define F_SCALE_ALPHA 1024u
#define F_SCALE_FIX 2048u

bool compare(uint fn, uint a, uint b)
{
    switch (fn) {
    case 0: return false;
    case 1: return true;
    case 2: return a < b;
    case 3: return a <= b;
    case 4: return a == b;
    case 5: return a >= b;
    case 6: return a > b;
    default: return a != b;
    }
}

int wrap(int c, int size, uint mode, int minv, int maxv)
{
    if (mode == 0)
        return c & (size - 1);
    if (mode == 1)
        return clamp(c, 0, size - 1);
    if (mode == 2)
        return clamp(c, minv, maxv);
    return (c & minv) | maxv;
}

int4 texel(int u, int t)
{
    int w = int(u_tex.x), h = int(u_tex.y);
    u = clamp(wrap(u, w, u_tex.z, int(u_region.x), int(u_region.y)), 0, w - 1);
    t = clamp(wrap(t, h, u_tex.w, int(u_region.z), int(u_region.w)), 0, h - 1);
    float4 f = tex.Load(int3(u, t, 0));
    int4 c;
    c.rgb = int3(round(f.rgb * 255.0));
    if ((u_func.x & F_FROM_TARGET) == 0) {
        c.a = int(round(f.a * 255.0));
    } else {
        c.a = int(round(f.a * 128.0));
        uint kind = u_misc.w;
        if (kind != 0) {
            // Targets keep the stored alpha; expand it through TEXA as a texture read would.
            int ta0 = int(u_misc.z & 0xFFu), ta1 = int((u_misc.z >> 8) & 0xFFu);
            bool aem = ((u_misc.z >> 16) & 1u) != 0;
            bool black = c.r == 0 && c.g == 0 && c.b == 0;
            if (kind == 1)
                c.a = (aem && black) ? 0 : ta0;
            else
                c.a = (c.a & 0x80) != 0 ? ta1 : (aem && black) ? 0 : ta0;
        }
    }
    return c;
}

int4 sample_texture(float s, float t)
{
    float u = s * float(u_tex.x), w = t * float(u_tex.y);
    if ((u_func.x & F_BILINEAR) == 0) {
        // The epsilon keeps texel-aligned coordinates on the texel the
        // reference backend picks, despite float interpolation error.
        return texel(int(floor(u + 1.0 / 1024.0)), int(floor(w + 1.0 / 1024.0)));
    }
    u -= 0.5;
    w -= 0.5;
    int u0 = int(floor(u)), w0 = int(floor(w));
    float fu = u - float(u0), fw = w - float(w0);
    float4 c0 = float4(texel(u0, w0)), c1 = float4(texel(u0 + 1, w0));
    float4 c2 = float4(texel(u0, w0 + 1)), c3 = float4(texel(u0 + 1, w0 + 1));
    float4 top = c0 + (c1 - c0) * fu, bottom = c2 + (c3 - c2) * fu;
    return clamp(int4(round(top + (bottom - top) * fw)), 0, 255);
}

float4 ps_main(VSOutput i) : SV_Target0
{
    uint flags = u_func.x;
    int4 c = clamp(int4(round(i.colour)), 0, 255);

    if (flags & F_TME) {
        float q = i.stq.z;
        float iq = q != 0.0 ? 1.0 / q : 0.0;
        int4 tx = sample_texture(i.stq.x * iq, i.stq.y * iq);
        int a = c.a;
        bool tcc = (flags & F_TCC) != 0;
        uint tfx = u_func.y;
        if (tfx == 0) {
            c.rgb = clamp((c.rgb * tx.rgb) >> 7, 0, 255);
            c.a = tcc ? clamp((a * tx.a) >> 7, 0, 255) : a;
        } else if (tfx == 1) {
            c.rgb = tx.rgb;
            c.a = tcc ? tx.a : a;
        } else {
            c.rgb = clamp(((c.rgb * tx.rgb) >> 7) + a, 0, 255);
            c.a = tcc ? (tfx == 2 ? clamp(a + tx.a, 0, 255) : tx.a) : a;
        }
    }

    if (flags & F_FGE) {
        int f = clamp(int(round(i.fog)), 0, 255);
        int3 fc = int3(u_misc.y & 0xFFu, (u_misc.y >> 8) & 0xFFu, (u_misc.y >> 16) & 0xFFu);
        c.rgb = (f * c.rgb + (255 - f) * fc) >> 8;
    }

    // A draw split into passes keeps only its share of the fragments here.
    uint select = u_misc.x;
    bool pass = compare(u_func.z, uint(c.a), u_func.w);
    if (((select & 3u) == 1u && !pass) || ((select & 3u) == 2u && pass))
        discard;
    uint pabe = (select >> 2) & 3u;
    if ((pabe == 1u && c.a < 0x80) || (pabe == 2u && c.a >= 0x80))
        discard;

    if (flags & F_DATE) {
        float dst = snapshot.Load(int3(int2(i.pos.xy), 0)).a;
        uint bit = dst > (127.5 / 128.0) ? 1u : 0u;
        if (bit != ((flags & F_DATM) ? 1u : 0u))
            discard;
    }

    if (flags & F_FBA)
        c.a |= 0x80;
    if (flags & F_QUANT_RGB)
        c.rgb &= 0xF8;
    if (flags & F_QUANT_A)
        c.a = (c.a & 0x80) != 0 ? 0x80 : 0;

    float a_out = float(min(c.a, 0x80)) / 128.0;
    float3 rgb = float3(c.rgb);
    // A blend factor above 1.0 (A or FIX above 0x80): multiply here, and add or
    // subtract with a factor of one. The GS floors, so a subtrahend rounds up.
    if (flags & (F_SCALE_ALPHA | F_SCALE_FIX)) {
        int k = (flags & F_SCALE_ALPHA) ? c.a : int(u_blend.y);
        int round_up = (u_blend.x & 16u) != 0u ? 127 : 0;
        rgb = float3((c.rgb * k + round_up) >> 7);
    }
    // The GS floors its blend and the GPU's blend unit rounds: move the source
    // term by just under half a level, through the factor it is multiplied by.
    uint bias = u_blend.x & 15u;
    if (bias != 0u) {
        float k = float(u_blend.y) / 128.0;
        float fs = bias == 1u ? 1.0 : bias == 2u ? a_out : bias == 3u ? 1.0 - a_out : bias == 4u ? k : 1.0 - k;
        if (fs > 1.0 / 256.0)
            rgb += ((u_blend.x & 16u) != 0u ? 0.49 : -0.49) / fs;
    }
    return float4(rgb / 255.0, a_out);
}

// ---- depth load: fills a depth target from GS memory ----

struct FullscreenOutput {
    float4 pos : SV_Position;
};

FullscreenOutput fullscreen_vs(uint id : SV_VertexID)
{
    FullscreenOutput o;
    float2 p = float2((id << 1) & 2, id & 2);
    o.pos = float4(p * float2(2.0, -2.0) + float2(-1.0, 1.0), 0.0, 1.0);
    return o;
}

Texture2D<float> depth_source : register(t0, space2);
SamplerState depth_sampler : register(s0, space2);

float depth_load_ps(FullscreenOutput i) : SV_Depth
{
    return depth_source.Load(int3(int2(i.pos.xy), 0));
}

// ---- wrap resolve: adds a COLCLAMP-off accumulation to its target ----

Texture2D<float4> wrap_sum : register(t0, space2);    // RGB sums / 255; alpha -1 where nothing was drawn
Texture2D<float4> wrap_before : register(t1, space2); // the target as it was
SamplerState wrap_sum_sampler : register(s0, space2);
SamplerState wrap_before_sampler : register(s1, space2);

float4 wrap_resolve_ps(FullscreenOutput i) : SV_Target0
{
    int3 at = int3(int2(i.pos.xy), 0);
    float4 sum = wrap_sum.Load(at), dst = wrap_before.Load(at);
    int3 v = (int3(round(dst.rgb * 255.0)) + int3(round(sum.rgb * 255.0))) & 255;
    return float4(float3(v) / 255.0, sum.a < 0.0 ? dst.a : sum.a);
}
