from tools import port_drive


def test_parse_state():
    state = port_drive.parse_state("@S frame=7 player=1.0,2.0,-3.5 player_mode=1f hp=100.000\n")
    assert state["frame"] == 7
    assert state["player"] == (1.0, 2.0, -3.5)
    assert state["player_mode"] == "1f"
    nan = port_drive.parse_state("@S grip=-nan(ind)\n")["grip"]
    assert nan != nan


def test_steer_is_relative_to_the_view():
    player, camera = (0, 0, 0), (0, 0, -5)  # looking towards +z
    assert port_drive.steer(player, camera, (0, 0, 10)) == (127, 0)  # ahead: up
    assert port_drive.steer(player, camera, (0, 0, -10)) == (127, 255)  # behind: down
    assert port_drive.steer(player, camera, (10, 0, 0)) == (255, 127)
    assert port_drive.steer(player, camera, (10, 0, 0), mirror=-1) == (0, 127)


def test_buttons():
    assert port_drive.buttons("start") == 0x8
    assert port_drive.buttons("cross") == 0x4000
    assert port_drive.buttons("r1+cross") == 0x4800
    assert port_drive.buttons("-") == 0
