"""Shared constants and path helpers for cpp-argon agent hooks."""

from pathlib import Path

CPP_EXTENSIONS = {".cpp", ".hpp", ".c", ".h"}
CPP_ROOTS = ("include", "tests", "examples")
CPP_EXCLUDED = ("tests/external",)
PY_ROOTS = ("scripts", "docs/scripts")


def is_under(rel_path: Path, prefixes: tuple[str, ...]) -> bool:
    rel_posix = rel_path.as_posix()
    return any(rel_posix == p or rel_posix.startswith(p + "/") for p in prefixes)
