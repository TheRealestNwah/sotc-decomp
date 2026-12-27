from tools import p2m2
from tools.port_sweep import parse_list, recording


def test_recording_is_idle_until_the_warp_then_seeded_input():
    rec = recording(warp=2000, frames=100, seed=1)
    assert len(rec.frames) == 2100
    assert not any(first.pressed for first, _ in rec.frames[:2000])
    assert rec == recording(2000, 100, 1) != recording(2000, 100, 2)
    assert all("start" not in first.pressed for first, _ in rec.frames[2000:])
    assert p2m2.parse(p2m2.write(rec)).frames == rec.frames


def test_parse_list():
    assert parse_list("1-3,7") == [1, 2, 3, 7]
