"""Check that every call of a Game code function passes what its definition takes.

The PS2 passes floats in other registers than ints, so a Matched function can
declare ``f(int *p, float x)`` for a definition ``f(float x, int *p)`` (the
"reorder the prototype" trick, docs/vu0.md). x86 cdecl passes arguments in
order, so the port would hand over the wrong values without any diagnostic.

Each file is compiled to LLVM IR for 32-bit x86, where typedefs, headers and
called function-pointer casts are already resolved, and every direct ``call`` is
compared with the ``define``: parameter count, order, float/int/64-bit classes
and return class. Calls of a function with no definition must agree with each
other. A call through a stored pointer can't be compared, so in ``src/`` one
passing both ints and floats must go through PS2_CALL (include/port.h), which
orders them for the callee at run time.

Needs clang, no game files. Exits 1 on any mismatch.
"""

from __future__ import annotations

import argparse
import concurrent.futures
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
GLOBS = ("src/xff/*/*.c", "port/vu0/*.c", "port/sdk/*.c", "port/runtime/*.c", "port/platform/*.c")

# A Win32 stdcall name keeps its "_name@bytes" decoration in IR.
SYMBOL = re.compile(r'@(?:"\\01)?"?([\w.$@?]+)"?\(')
RETURN = re.compile(r"\b(void|float|double|i\d+|ptr)\b|(%[\w.]+|\{[^}]*\}|<[^>]*>|\[[^\]]*\])")


def split_top(text: str) -> tuple[list[str], int]:
    """Splits the argument list that starts after "(" at depth 0; returns it and its end."""
    parts, depth, start = [], 0, 0
    for i, c in enumerate(text):
        if c in "([{<":
            depth += 1
        elif c in ")]}>":
            if depth == 0:
                return parts + ([text[start:i].strip()] if text[start:i].strip() else []), i
            depth -= 1
        elif c == "," and depth == 0:
            parts.append(text[start:i].strip())
            start = i + 1
    raise ValueError(f"unterminated argument list: {text}")


def kind(param: str) -> str:
    """The stack class of an IR parameter: what x86 cdecl cares about."""
    if param == "...":
        return "..."
    if "sret(" in param:
        return "sret"
    if "byval(" in param or param[0] in "%[{<":
        return "struct"
    word = param.split()[0]
    return {"float": "float", "double": "double", "i64": "int64"}.get(word, "int")


def signature(head: str, args: str) -> tuple[str, tuple[str, ...]]:
    """(return class, parameter classes) from the text around the symbol."""
    words = RETURN.findall(head)
    word = (words[-1][0] or words[-1][1]) if words else "void"
    ret = "void" if word == "void" else kind(word)
    return ret, tuple(kind(p) for p in split_top(args)[0])


def parse_ir(ir: str) -> tuple[dict, list]:
    """({name: (signature, internal)} defined, [(name, signature, function, result read)])."""
    defines, calls, inside, body = {}, [], "", []

    def close() -> None:
        text = "\n".join(line for line, _ in body)
        for line, call in body:
            if call is None:
                continue
            result = re.match(r"(%[\w.]+) = ", line)
            read = bool(result) and len(re.findall(re.escape(result[1]) + r"(?![\w.])", text)) > 1
            calls.append((*call, inside, read))
        body.clear()

    for line in ir.splitlines():
        line = line.strip()
        if line == "}":
            close()
            continue
        use = re.match(r"(define)\b|(?:%[\w.]+ = )?(?:tail |musttail )?(call)\b", line)
        match = SYMBOL.search(line) if use else None
        if not match or match[1].startswith("llvm."):
            body.append((line, None))  # includes indirect calls and intrinsics
            continue
        head = line[: match.start()]
        # A variadic call spells the function type before the symbol.
        head = re.sub(r"\([^()]*\.\.\.\)\s*$", "", head)
        sig = signature(head, line[match.end() :])
        if use[1]:
            inside = match[1]
            defines[inside] = (sig, " internal " in head)
        else:
            body.append((line, (match[1], sig)))
    close()
    return defines, calls


def mixed_pointer_calls(ir: str) -> list[str]:
    """Functions that call through a pointer passing both ints and floats."""
    found, inside = [], ""
    for line in ir.splitlines():
        line = line.strip()
        if line.startswith("define"):
            inside = SYMBOL.search(line)[1]
            continue
        call = re.match(r"(?:%[\w.]+ = )?(?:tail |musttail )?call ([^@]*?)%[\w.]+\(", line)
        if not call or " asm " in line:
            continue
        params = set(signature(call[1], line[call.end() :])[1])
        if params & {"float", "double"} and params & {"int", "int64", "struct"}:
            found.append(inside)
    return found


def byval_overrides(ir: str) -> list[str]:
    """Functions declared with a struct by value and called, through a cast,
    with a pointer: LLVM gives the call the declaration's `byval`, and copies
    the struct onto the stack instead of passing the pointer."""
    byval: dict[str, list[bool]] = {}
    calls: list[tuple[str, list[bool]]] = []
    for line in ir.splitlines():
        line = line.strip()
        use = re.match(r"(declare|define)\b|(?:%[\w.]+ = )?(?:tail |musttail )?(call)\b", line)
        match = SYMBOL.search(line) if use else None
        if not match:
            continue
        flags = ["byval(" in a for a in split_top(line[match.end() :])[0]]
        if use[1]:
            byval[match[1]] = flags
        else:
            calls.append((match[1], flags))
    found = set()
    for name, given in calls:
        declared = byval.get(name, [])
        if any(d and i < len(given) and not given[i] for i, d in enumerate(declared)):
            found.add(name)
    return sorted(found)


def describe(sig: tuple) -> str:
    return f"{sig[0]}({', '.join(sig[1]) or 'void'})"


def bad_return(ret: str, use_ret: str, read: bool) -> bool:
    """x86 returns floats on the x87 stack, which every call must leave balanced."""
    floats = ("float", "double")
    if ret == use_ret:
        return False
    if ret in floats or use_ret in floats or "sret" in (ret, use_ret):
        return True
    # A void callee leaves garbage, an int one only half of an int64.
    return read and (ret == "void" or use_ret == "int64")


def problem(definition: tuple, use: tuple, read: bool = True) -> str | None:
    """Why this call is wrong for that definition, or None."""
    (ret, params), (use_ret, use_params) = definition, use
    reasons = []
    fixed = params[: params.index("...")] if "..." in params else params
    given = use_params[: use_params.index("...")] if "..." in use_params else use_params
    if "..." in params or "..." in use_params:
        if given[: len(fixed)] != fixed:
            reasons.append("fixed arguments differ")
    elif fixed != given:
        if sorted(fixed) == sorted(given):
            reasons.append("argument order")
        elif given[: len(fixed)] == fixed:
            pass  # cdecl: the callee ignores extra arguments
        elif fixed[: len(given)] == given:
            reasons.append("missing arguments")
        else:
            reasons.append("argument types")
    if bad_return(ret, use_ret, read):
        reasons.append("return type")
    return ", ".join(reasons) or None


def conflict(forms: list[tuple]) -> bool:
    """Whether calls of a function with no definition here disagree about its stack."""
    # An 8-byte argument takes two slots whether it is called int64 or double.
    params = [
        tuple("int64" if k == "double" else k for k in p[: p.index("...") if "..." in p else None])
        for _, p in forms
    ]
    longest = max(params, key=len)
    returns = {r for r, _ in forms if r != "void"}
    return len(returns) > 1 or any(p != longest[: len(p)] for p in params)


def check(irs: dict[str, str]) -> list[str]:
    """One line per mismatch, from {file name: IR text}."""
    defines: dict[tuple[str, str], tuple] = {}
    uses: dict[tuple[str, str], dict[tuple, set[str]]] = {}
    for path, ir in irs.items():
        local, calls = parse_ir(ir)
        for name, (sig, internal) in local.items():
            defines.setdefault((path if internal else "", name), (sig, path))
        for name, sig, inside, read in calls:
            key = (path if name in local and local[name][1] else "", name)
            uses.setdefault(key, {}).setdefault((sig, read), set()).add(f"{path}: {inside}")
    lines = [
        f"{name}: {path} calls through a pointer mixing ints and floats: use PS2_CALL"
        for path, ir in irs.items()
        if path.startswith("src/")
        for name in mixed_pointer_calls(ir)
    ]
    lines += [
        f"{name}: declared with a struct by value but passed a pointer, in {path}"
        for path, ir in irs.items()
        for name in byval_overrides(ir)
    ]
    for key in sorted(uses):
        name = key[1]
        if key in defines:
            sig, path = defines[key]
            found: dict[tuple, set[str]] = {}
            for (use, read), where in uses[key].items():
                if why := problem(sig, use, read):
                    found.setdefault((why, use), set()).update(where)
            for (why, use), where in sorted(found.items()):
                lines.append(
                    f"{name}: {why}: defined {describe(sig)} in {path}, "
                    f"used as {describe(use)} by {', '.join(sorted(where))}"
                )
        elif conflict([(s if read else ("void", s[1])) for s, read in uses[key]]):
            forms = "; ".join(
                f"{describe(sig)} by {', '.join(sorted(where))}"
                for (sig, _), where in sorted(uses[key].items())
            )
            lines.append(f"{name}: declared differently, no definition: {forms}")
    return lines


def find_clang() -> str | None:
    default = r"C:\Program Files\LLVM\bin\clang.exe"
    return shutil.which("clang") or (default if os.path.exists(default) else None)


def compile_ir(clang: str, path: Path) -> tuple[str, str | None]:
    """(IR, error) for one file, with the port's flags."""
    target = ["-target", "i686-pc-windows-msvc"] if os.name == "nt" else ["-m32"]
    if os.name == "nt" and "src" in path.parts:
        # As the port builds Game code: this target passes a struct by value
        # on the stack where the MSVC one hands over a pointer.
        target = ["-target", "i686-pc-windows-gnu", "-mno-ms-bitfields", "-fms-extensions"]
    port = ROOT / "port"
    includes = [ROOT / "include", port, path.parent]
    includes += [port / d for d in ("vu0", "sdk", "runtime", "render", "sound", "disc", "platform")]
    standard = "gnu89" if "src" in path.parts else "gnu11"
    command = [
        clang,
        *target,
        "-S",
        "-emit-llvm",
        "-O0",
        "-Wno-everything",
        "-ffp-contract=off",
        f"-std={standard}",
    ]
    command += ["-Werror=implicit-function-declaration", "-DTARGET_PC"]
    command += ["-D_CRT_SECURE_NO_WARNINGS", "-D_GNU_SOURCE"]
    command += [f"-I{p}" for p in includes] + [str(path), "-o", "-"]
    done = subprocess.run(command, capture_output=True, text=True, errors="replace")
    return done.stdout, None if done.returncode == 0 else done.stderr


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("files", nargs="*", type=Path, help="default: the port's C sources")
    files = parser.parse_args().files or [
        p
        for g in GLOBS
        for p in sorted(ROOT.glob(g))
        if not p.name.startswith("sdl_") and not p.stem.endswith("_sdl")  # need SDL's headers
    ]
    clang = find_clang()
    if clang is None:
        print("clang not found", file=sys.stderr)
        return 2
    paths = [p.resolve() for p in files]
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as pool:
        results = list(pool.map(lambda p: compile_ir(clang, p), paths))
    irs, failed = {}, []
    for path, (ir, error) in zip(paths, results, strict=True):
        name = path.relative_to(ROOT).as_posix() if path.is_relative_to(ROOT) else str(path)
        if error is None:
            irs[name] = ir
        else:
            failed.append(f"{name}: does not compile: {error.strip().splitlines()[0]}")
    lines = check(irs)
    print("\n".join(failed + lines))
    print(f"{len(irs)} files, {len(failed)} failed, {len(lines)} mismatches")
    return 1 if failed or lines else 0


if __name__ == "__main__":
    sys.exit(main())
