"""Run commands sent over stdin, one JSON line each, and answer on stdout.

    wsl -e python3 tools/wsl_exec_server.py

Starting `wsl.exe` costs a few hundred milliseconds, which dominated each
permuter candidate's compile (tools/permute.py). One long-lived server per
permuter worker pays that once. Requests are JSON arrays (argv); each answer
is a JSON object with `returncode`, `stdout` and `stderr`. Standard library
only, since it runs under WSL's own python3.
"""

from __future__ import annotations

import json
import subprocess
import sys


def handle(line: str) -> dict:
    argv = json.loads(line)
    if not isinstance(argv, list) or not all(isinstance(a, str) for a in argv) or not argv:
        return {"returncode": -1, "stdout": "", "stderr": "request must be a non-empty argv list"}
    try:
        result = subprocess.run(argv, capture_output=True, text=True, errors="replace")
    except OSError as e:
        return {"returncode": -1, "stdout": "", "stderr": str(e)}
    return {"returncode": result.returncode, "stdout": result.stdout, "stderr": result.stderr}


def main() -> int:
    for line in sys.stdin:
        if not line.strip():
            continue
        sys.stdout.write(json.dumps(handle(line)) + "\n")
        sys.stdout.flush()
    return 0


if __name__ == "__main__":
    sys.exit(main())
