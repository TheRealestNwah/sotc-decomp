import json

from tools import ee_cc, ee_cflags


def test_render_sorts_one_entry_per_line():
    text = ee_cflags.render({"src/b.c": ["-x"], "src/a.c": ["-y", "-z"]})
    assert text == '{\n  "src/a.c": ["-y", "-z"],\n  "src/b.c": ["-x"]\n}\n'
    assert json.loads(text) == {"src/a.c": ["-y", "-z"], "src/b.c": ["-x"]}
    assert ee_cflags.render({}) == "{\n}\n"


def test_main_sorts_in_place_and_check_reports(tmp_path, capsys):
    path = tmp_path / "ee_cflags.json"
    path.write_text(json.dumps({"z.c": ["-a"], "a.c": ["-b"]}, indent=2), encoding="utf-8")
    assert ee_cflags.main([str(path), "--check"]) == 1
    assert "isn't sorted" in capsys.readouterr().err
    assert ee_cflags.main([str(path)]) == 0
    assert path.read_text(encoding="utf-8").index("a.c") < path.read_text().index("z.c")
    assert ee_cflags.main([str(path), "--check"]) == 0


def test_repository_cflags_are_sorted_and_readable():
    # Merge conflicts on this file came from entries appended at the end;
    # keep it sorted (python tools/ee_cflags.py fixes it).
    assert ee_cflags.main(["--check"]) == 0
    settings = json.loads(ee_cflags.CFLAGS_JSON.read_text(encoding="utf-8"))
    for path in settings:
        assert ee_cc.source_cflags(ee_cflags.ROOT / path, ee_cflags.ROOT)[2:] == settings[path]
