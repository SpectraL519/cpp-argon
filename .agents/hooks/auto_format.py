#!/usr/bin/env python3
"""PostToolUse hook: auto-format edited C++ and Python files in cpp-argon."""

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


def main() -> None:
    try:
        payload = json.load(sys.stdin)
    except Exception:
        print("{}")
        return

    tool_call = payload.get("toolCall") or {}
    args = tool_call.get("args") or {}
    raw_path = args.get("Path") or args.get("path")
    if not raw_path:
        print("{}")
        return

    repo_root = Path(__file__).resolve().parents[2]
    target = Path(raw_path).resolve()

    if not target.is_file():
        print("{}")
        return

    try:
        rel_path = target.relative_to(repo_root)
    except ValueError:
        print("{}")
        return

    if target.suffix in CPP_EXTENSIONS:
        if is_under(rel_path, CPP_ROOTS) and not is_under(rel_path, CPP_EXCLUDED):
            formatter = shutil.which("clang-format-18") or shutil.which("clang-format")
            if formatter:
                subprocess.run(
                    [formatter, "-i", str(target)],
                    cwd=repo_root,
                    stdout=subprocess.DEVNULL,
                    stderr=subprocess.DEVNULL,
                    check=False,
                )
    elif target.suffix == ".py" and is_under(rel_path, PY_ROOTS):
        uv = shutil.which("uv")
        if uv:
            subprocess.run(
                [uv, "run", "ruff", "format", str(target)],
                cwd=repo_root,
                stdout=subprocess.DEVNULL,
                stderr=subprocess.DEVNULL,
                check=False,
            )

    print("{}")


if __name__ == "__main__":
    main()
