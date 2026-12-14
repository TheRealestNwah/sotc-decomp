"""The checked-in GPU shader header must be generated from the current HLSL."""

import importlib.util
from pathlib import Path

SCRIPT = (
    Path(__file__).resolve().parent.parent / "port" / "render" / "shaders" / "compile_shaders.py"
)


def load():
    spec = importlib.util.spec_from_file_location("compile_shaders", SCRIPT)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def test_header_matches_hlsl():
    shaders = load()
    assert shaders.recorded_hash() == shaders.source_hash(), (
        "port/render/gs_gpu_shaders.h is stale: run port/render/shaders/compile_shaders.py"
    )


def test_header_has_every_shader():
    shaders = load()
    text = shaders.HEADER.read_text(encoding="ascii")
    for name, _entry, _profile in shaders.SHADERS:
        assert f"{name}_dxil[" in text


def test_hash_ignores_line_endings(tmp_path):
    shaders = load()
    lf = tmp_path / "lf.hlsl"
    crlf = tmp_path / "crlf.hlsl"
    lf.write_bytes(b"a\nb\n")
    crlf.write_bytes(b"a\r\nb\r\n")
    assert shaders.source_hash(lf) == shaders.source_hash(crlf)


def test_render_header(tmp_path):
    shaders = load()
    text = shaders.render_header([("x", bytes(range(20)))], "abc")
    assert '#define GS_GPU_SHADERS_SOURCE_SHA256 "abc"' in text
    assert "static const unsigned char x_dxil[20]" in text
    header = tmp_path / "h.h"
    header.write_text(text, encoding="ascii")
    assert shaders.recorded_hash(header) == "abc"
