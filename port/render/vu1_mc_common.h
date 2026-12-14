/*
 * Pieces shared by the C translations of the VU1 microprogram sets
 * (vu1_mc_*.c, docs/vu1-microprograms.md). The rigid and skinned sets were
 * built from common source files: the same data memory map, the same entry
 * points for constants and matrices, the same end of batch with its
 * triangle clipper, and the same reflection passes. Each function here is
 * one of those pieces, with parameters for what the sets do differently.
 *
 * Data memory (qword addresses):
 *   TOP           batch: GIF tag (NLOOP in x, output address in w), then the vertices
 *   0x360, 0x380  clipping polygons (3 qwords a vertex, or 2 without texture)
 *   0x3A0         GIF tag for clipped polygons, followed by their vertices
 *   0x3C0-0x3C3   screen matrix          0x3C4-0x3C7  clip-test matrix
 *   0x3C8-0x3CB   clipping matrix        0x3CC-0x3CF  copy of the local matrix
 *   0x3D0         constants: x fog scale, y alpha scale, w fog base
 *   0x3D8-0x3DB   light direction matrix 0x3DC-0x3DF  light colour matrix
 *   0x3E4         y and z replace the constants' y and z (x: the skinned sets' morph weight;
 *                 w: MC_SKIN_DISSOLVE's fade)
 *   0x3E8-0x3EB   clip-test x local      0x3EC-0x3EF  clipping x local
 *   0x3F0, 0x3F1  GIF tags for the two passes
 *   0x3F2         flat colour for the reflection passes
 *   0x3F3         x, y: texture wrap mode per pass; z: no culling; w: current mode
 *   0x3F4, 0x3F6  GS register packets for the two passes
 *   0x3F8         w: alpha scale (MC_SKIN's alpha-scaled mode)
 *   0x3F9         scratch: vertex count, output address, clip count, return address
 */
#ifndef SOTC_PORT_RENDER_VU1_MC_COMMON_H
#define SOTC_PORT_RENDER_VU1_MC_COMMON_H

#include "vu1_mc_util.h"

/* Registers that live across calls. */
#define M_SCREEN (&vu->vf[1]) /* VF01-04: screen x local */
#define M_CLIP (&vu->vf[5])   /* VF05-08: clip-test (or clipping) x local */
#define M_COLOR (&vu->vf[9])  /* VF09-12: light colours */
#define M_LIGHT (&vu->vf[13]) /* VF13-16: light directions x local */
#define K (vu->vf[17])        /* VF17: x fog scale, y alpha scale, z, w fog base */

enum {
    MEM_POLY_A = 0x360,
    MEM_POLY_B = 0x380,
    MEM_CLIP_TAG = 0x3A0,
    MEM_SCREEN = 0x3C0,
    MEM_CLIPTEST = 0x3C4,
    MEM_CLIPPING = 0x3C8,
    MEM_LOCAL = 0x3CC,
    MEM_CONST = 0x3D0,
    MEM_LIGHT = 0x3D8,
    MEM_COLOR = 0x3DC,
    MEM_CONST2 = 0x3E4,
    MEM_CLIPTEST_LOCAL = 0x3E8,
    MEM_CLIPPING_LOCAL = 0x3EC,
    MEM_TAG1 = 0x3F0,
    MEM_TAG2 = 0x3F1,
    MEM_FLAT = 0x3F2,
    MEM_MODE = 0x3F3,
    MEM_REGS1 = 0x3F4,
    MEM_REGS2 = 0x3F6,
    MEM_ALPHA = 0x3F8,
    MEM_SCRATCH = 0x3F9
};

static inline float vu1_mc_fog_base(const struct vu1 *vu)
{
    return K.f[VW] * 1.0f; /* MULA.w ACC, VF17, VF00 */
}

/* A fog value clamped to 0..255 (MINIi, then MAXx). */
static inline float vu1_mc_fog_clamped(float fog)
{
    return vu1_max(vu1_min(fog, 255.0f), 0.0f);
}

/* ---- the batch header ---- */

struct vu1_mc_batch {
    uint16_t top;   /* VI11: the batch */
    uint16_t count; /* vertices */
    uint16_t out;   /* VI06: output buffer */
    uint16_t clips; /* VI08: triangles left for the clipper */
};

/* Reads the GIF tag at TOP and copies it to the output buffer. */
struct vu1_mc_batch vu1_mc_batch_begin(struct vu1 *vu);

/*
 * The part of every transform loop that decides how a strip triangle ending
 * at this vertex is drawn: if any of the last three vertices is outside the
 * clip-test box, the GS skips it (ADC), and unless it is wholly outside one
 * plane it is marked for the clipper (`first_two` is the loop's counter of
 * the strip's first two vertices, which start no triangle).
 */
struct vu1_mc_mark {
    int needs;     /* any of the last three outside */
    uint16_t near; /* any of them past the near plane: the flag the clipper's culling reads */
    int clip;      /* marked for clipping */
};

struct vu1_mc_mark vu1_mc_mark_triangle(const struct vu1 *vu, int16_t first_two);

/*
 * The mark of the sets built without culling (MC_SOLID_DISSOLVE,
 * MC_SOLID_POINTLIGHT), after the vertex's output: if the triangle needs
 * clipping (vu1_mc_mark_triangle), ADC on its XYZF2 (`out` is the slot
 * after it, 3 qwords a vertex), and 0x8000 in its ST w if the clipper is to
 * take it, counted in *clips. There is no near flag in the batch.
 */
void vu1_mc_mark_vertex(struct vu1 *vu, uint16_t out, int16_t first_two, uint16_t *clips);

/*
 * Whether the last three vertices are all outside one plane of the
 * clip-test box: -y, +y, -x, +x and -z, and with `far_plane` +z too.
 */
int vu1_mc_triangle_outside_one_plane(const struct vu1 *vu, int far_plane);

/* ---- the clipper ---- */

/*
 * Clips the polygon in MEM_POLY_A (`n` vertices, `stride` qwords each:
 * position first) against five planes (not the far plane) through VF05-08,
 * ping-ponging between the two polygon buffers. Returns the vertex count
 * left in MEM_POLY_B (0 if nothing is left), and in *last the vertex the
 * hardware's registers hold afterwards. `scratch_diff` (0 for none) is
 * where the untextured clipper leaves each edge's difference.
 */
int vu1_mc_clip_polygon(struct vu1 *vu, int n, int stride, uint32_t scratch_diff, vu1_vec *last);

/*
 * Draws a clipped polygon from MEM_POLY_B as a fan: first a lone tag that
 * starts a new primitive, then the tag with NLOOP = n and the vertices.
 * Every vertex's ST w is `st_w`, the w of the last texture coordinates the
 * clipper loaded (the microcode never rewrites it).
 */
void vu1_mc_emit_polygon(struct vu1 *vu, int n, int textured, float st_w);

/*
 * The same with the fog constants (x scale, w base) in VF`k_reg` instead of
 * VF17, and `eop` instead of 0x8000 as the tag's EOP bit (MC_PARTICLE keeps
 * its constants in VF12 and the bit in VI06).
 */
void vu1_mc_emit_polygon_with(struct vu1 *vu, int n, int textured, float st_w, int k_reg, uint16_t eop);

/*
 * Decides whether a strip triangle that needs clipping is drawn at all:
 * not when it faces away. `near` is the -z flag the transform stored for it;
 * a triangle crossing the near plane is always clipped, and so is every
 * triangle when 0x3F3 z is set, unless `always_cull`. xyzf points at the
 * XYZF2 qword of its last vertex in the output; `left` is how many
 * vertices remained after it.
 */
int vu1_mc_triangle_faces_camera(struct vu1 *vu, uint16_t xyzf, uint16_t near, uint16_t left, int stride,
                                 int always_cull);

/* ---- the end of a batch ---- */

/* How a set's strip is laid out, for the clipping pass at the end of a batch. */
struct vu1_mc_strip {
    int in_stride;   /* qwords a vertex in the batch */
    int out_stride;  /* qwords a vertex in the output: 3 with texture, 2 without */
    int textured;    /* position, ST, colour; else position and colour */
    int uv_slot;     /* textured: where ST and colour are in a batch vertex */
    int col_slot;
    int mode;        /* textured: texture wrap mode for recentring, or -1 for none */
    int swap_matrix; /* textured: clip with the clipping matrix instead of the clip-test one */
    int flat_layout; /* untextured: lit layout (position, normal, colour) */
    int always_cull; /* textured: cull even when 0x3F3 z asks for no culling */
    int never_cull;  /* textured: no back-face culling at all (and no count kept for it at 0x3F9 x) */
    float third;     /* textured: recentring's 1/3 (I), or 0 for 0.333333313 */
};

/*
 * The clipper's part for one textured strip triangle, after any culling:
 * position (w 1), ST and colour of the three vertices before `in` (with the
 * strip's stride and slots) go to 0x360, ST recentred by the strip's mode,
 * then clipped and sent.
 */
void vu1_mc_clip_textured_triangle(struct vu1 *vu, uint16_t in, const struct vu1_mc_strip *s);

/*
 * The end of a batch: remember where things are, clip the triangles the
 * transform marked (their ST w, or their position w without texture, is
 * 0x8000), then send the strip. `ret` is the microcode's return address,
 * left in the scratch qword.
 */
void vu1_mc_batch_end(struct vu1 *vu, const struct vu1_mc_batch *b, uint16_t ret, const struct vu1_mc_strip *s);

/*
 * The second pass of a two-texture model: the second texture coordinates
 * are the z and w of the first ones in the batch (moved, not converted).
 * They are written over x and y for the clipper, and times the output's Q
 * into its ST; then the end of the batch (`strip`: the batch's stride and
 * ST slot). Leaves the last ST in VF26. With `via_vf25` (the rigid sets'
 * version) the coordinates pass through VF25, which is left holding the
 * last ones in x and y and the z and w of the output qword after the last.
 */
void vu1_mc_second_uv(struct vu1 *vu, uint16_t ret, const struct vu1_mc_strip *strip, int via_vf25);

/* ---- reflection passes ---- */

/*
 * A second pass over a lit batch that draws the strip again with a flat
 * colour (MEM_FLAT), alpha from the first pass's colour times a constant,
 * and both texture coordinates from one value mapped from -1..1 to 0..1:
 *   LOCAL   the normal's x and y (u and v differ)
 *   FACING  the view-space normal's z
 *   SPHERE  the view-space normal along the normalised view-space position
 *   VIEW    the view-space normal's x and y (u and v differ)
 * The view space is `view` (three rows), the positions' translation VF24.
 * u and v are (value + 1) times `uv_scale`.
 */
enum vu1_mc_reflection { VU1_MC_REFLECT_LOCAL, VU1_MC_REFLECT_FACING, VU1_MC_REFLECT_SPHERE, VU1_MC_REFLECT_VIEW };

struct vu1_mc_reflection_pass {
    enum vu1_mc_reflection kind;
    const vu1_vec *view;       /* three rows */
    int alpha_field;           /* the constant (VF17 field) that scales alpha */
    unsigned rgba_mask;        /* what of RGBA is written to the output */
    float uv_scale;            /* I: maps -1..1 to 0..1 (0.5), or not quite (0.4) */
    int stale_first_position;  /* sphere: the first vertex uses VF18 as its position, never loaded */
    struct vu1_mc_strip strip; /* the batch (normal at 1, ST at 2, colour at 3) and its clipping pass */
};

void vu1_mc_reflection(struct vu1 *vu, uint16_t ret, const struct vu1_mc_reflection_pass *p);

/* ---- entry points ---- */

/* The local matrix at TOP, multiplied into the screen, clip-test, clipping and light matrices. */
void vu1_mc_load_matrices(struct vu1 *vu);

/* The camera matrices themselves (no local matrix). */
void vu1_mc_camera_matrices(struct vu1 *vu);

#endif
