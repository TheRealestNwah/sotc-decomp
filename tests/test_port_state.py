"""The port's --state writes what the state map records (port/game/main.c)."""

import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def test_port_writes_the_state_maps_fields():
    fields = tomllib.loads((ROOT / "config/refrun/state.toml").read_text())["field"]
    main = (ROOT / "port/game/main.c").read_text()
    for field in fields:
        assert f'\\"{field["name"]}\\":' in main
        if field["type"] == "bytes":
            assert f"i < {field['size']}; i++)" in main
