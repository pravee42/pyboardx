from __future__ import annotations

import argparse
import shutil
import subprocess
from pathlib import Path

from .compiler import CompileError, compile_file


DEFAULT_BUILD_DIR = Path("build/pyboardx")


def _sketch_name(target: str) -> str:
    return "main.ino" if target in {"esp32", "arduino", "arduino_uno", "uno"} else "main.cpp"


def build(args: argparse.Namespace) -> int:
    source = Path(args.source)
    output_dir = Path(args.output_dir) / args.target
    output_dir.mkdir(parents=True, exist_ok=True)
    output_file = output_dir / _sketch_name(args.target)

    generated = compile_file(source, args.target)
    output_file.write_text(generated, encoding="utf-8")
    print(f"Generated {output_file}")
    return 0


def flash(args: argparse.Namespace) -> int:
    arduino_cli = shutil.which("arduino-cli")
    if arduino_cli is None:
        raise CompileError("arduino-cli was not found on PATH; install it to flash Arduino/ESP32 targets")

    fqbn = args.fqbn
    sketch_dir = Path(args.build_dir) / args.target
    command = [arduino_cli, "upload", "-p", args.port, "--fqbn", fqbn, str(sketch_dir)]
    subprocess.run(command, check=True)
    return 0


def run(args: argparse.Namespace) -> int:
    build(args)
    return flash(args)


def make_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(prog="pyboardx", description="Build and flash PyBoardX programs")
    subcommands = parser.add_subparsers(dest="command", required=True)

    build_parser = subcommands.add_parser("build", help="Compile a PyBoardX Python file into target code")
    build_parser.add_argument("source", help="Input .py file")
    build_parser.add_argument("--target", default="arduino_uno", help="Target board, e.g. esp32 or arduino_uno")
    build_parser.add_argument("--output-dir", default=str(DEFAULT_BUILD_DIR), help="Generated code directory")
    build_parser.set_defaults(func=build)

    flash_parser = subcommands.add_parser("flash", help="Upload previously generated firmware")
    flash_parser.add_argument("--target", default="arduino_uno")
    flash_parser.add_argument("--build-dir", default=str(DEFAULT_BUILD_DIR))
    flash_parser.add_argument("--port", required=True)
    flash_parser.add_argument("--fqbn", default="arduino:avr:uno")
    flash_parser.set_defaults(func=flash)

    run_parser = subcommands.add_parser("run", help="Build and upload in one command")
    run_parser.add_argument("source")
    run_parser.add_argument("--target", default="arduino_uno")
    run_parser.add_argument("--output-dir", default=str(DEFAULT_BUILD_DIR))
    run_parser.add_argument("--build-dir", default=str(DEFAULT_BUILD_DIR))
    run_parser.add_argument("--port", required=True)
    run_parser.add_argument("--fqbn", default="arduino:avr:uno")
    run_parser.set_defaults(func=run)

    return parser


def main() -> int:
    parser = make_parser()
    args = parser.parse_args()
    try:
        return args.func(args)
    except (CompileError, subprocess.CalledProcessError) as exc:
        parser.exit(1, f"pyboardx: error: {exc}\n")


if __name__ == "__main__":
    raise SystemExit(main())
