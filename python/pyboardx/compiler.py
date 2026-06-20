from __future__ import annotations

from pathlib import Path


class CompileError(RuntimeError):
    """Raised when native compilation fails or the extension is unavailable."""


def _native_module():
    try:
        from . import _pyboardx_native  # type: ignore[attr-defined]
    except ImportError as exc:
        try:
            import _pyboardx_native  # type: ignore[import-not-found]
        except ImportError:
            raise CompileError(
                "PyBoardX native compiler extension is not installed. "
                "Build with CMake and pybind11 to enable compilation."
            ) from exc
    return _pyboardx_native


def compile_source(source: str, target: str = "arduino_uno") -> str:
    try:
        return _native_module().compile(source, target)
    except Exception as exc:  # native exceptions are converted by pybind11
        if isinstance(exc, CompileError):
            raise
        raise CompileError(str(exc)) from exc


def compile_file(path: str | Path, target: str = "arduino_uno") -> str:
    return compile_source(Path(path).read_text(encoding="utf-8"), target)
