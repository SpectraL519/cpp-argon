#!/usr/bin/env python3
"""Stop hook: run fast formatting and license checks when relevant files changed."""

import json
import shutil
import subprocess
import sys
from pathlib import Path

CPP_EXTENSIONS = {".cpp", ".hpp", ".c", ".h"}
CPP_ROOTS = ("include", "tests", "examples")
CPP_EXCLUDED = ("tests/external",)
PY_ROOTS = ("scripts", "docs/scripts")


def is_under(rel_path: Path, prefixes: tuple[str, ...]) -> bool:
    rel_posix = rel_path.as_posix()
    return any(rel_posix == p or rel_posix.startswith(p + "/") for p in prefixes)


def get_changed_files(repo_root: Path) -> list[str]:
    result = subprocess.run(
        ["git", "status", "--porcelain"],
        cwd=repo_root,
        capture_output=True,
        text=True,
        check=False,
    )
    if result.returncode != 0:
        return []

    changed: list[str] = []
    for line in result.stdout.splitlines():
        if len(line) < 4:
            continue
        path_part = line[3:].strip()
        if " -> " in path_part:
            path_part = path_part.split(" -> ", 1)[1]
        changed.append(path_part)
    return changed


def run_check(cmd: list[str], cwd: Path) -> tuple[bool, str]:
    result = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, check=False)
    if result.returncode == 0:
        return True, ""
    output = (result.stdout + "\n" + result.stderr).strip()
    lines = output.splitlines()
    snippet = "\n".join(lines[-15:]) if len(lines) > 15 else output
    return False, snippet


def main() -> None:
    try:
        payload = json.load(sys.stdin)
    except Exception:
        print(json.dumps({"decision": "allow"}))
        return

    # Only gate normal completions, and never loop if we already forced continuation.
    if payload.get("terminationReason") != "NO_TOOL_CALL" or payload.get(
        "continuationActive", False
    ):
        print(json.dumps({"decision": "allow"}))
        return

    repo_root = Path(__file__).resolve().parents[2]
    changed = get_changed_files(repo_root)
    if not changed:
        print(json.dumps({"decision": "allow"}))
        return

    changed_paths = [Path(p) for p in changed]
    cpp_changed = any(
        p.suffix in CPP_EXTENSIONS
        and is_under(p, CPP_ROOTS)
        and not is_under(p, CPP_EXCLUDED)
        for p in changed_paths
    )
    include_changed = any(
        p.suffix in CPP_EXTENSIONS and is_under(p, ("include",)) for p in changed_paths
    )
    py_changed = any(p.suffix == ".py" and is_under(p, PY_ROOTS) for p in changed_paths)

    uv = shutil.which("uv")
    if not uv:
        print(json.dumps({"decision": "allow"}))
        return

    failures: list[str] = []

    if cpp_changed:
        formatter = (
            "clang-format-18" if shutil.which("clang-format-18") else "clang-format"
        )
        ok, out = run_check(
            [uv, "run", "python", "scripts/format.py", "--check", "-exe", formatter],
            repo_root,
        )
        if not ok:
            failures.append(f"C++ formatting check failed:\n{out}")

    if py_changed:
        ok, out = run_check([uv, "run", "ruff", "format", "--check"], repo_root)
        if not ok:
            failures.append(f"Python formatting check failed:\n{out}")

    if include_changed:
        ok, out = run_check(
            [uv, "run", "python", "scripts/check_license.py"], repo_root
        )
        if not ok:
            failures.append(f"License header check failed:\n{out}")

    if failures:
        reason = (
            "Pre-stop quality checks failed. Please fix the issues below before finishing:\n\n"
            + "\n\n".join(failures)
        )
        print(json.dumps({"decision": "continue", "reason": reason}))
    else:
        print(json.dumps({"decision": "allow"}))


if __name__ == "__main__":
    main()
