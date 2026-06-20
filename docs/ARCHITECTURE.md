# PyBoardX Architecture

## Folder Structure

- `core/include/pyboardx`: public C++ API for diagnostics, IR, parser, and target generation.
- `core/src`: implementation of the C++ compiler core.
- `bindings/python`: pybind11 module that exposes the compiler core to Python.
- `python/pyboardx`: Python API classes and CLI.
- `tests/cpp`: dependency-free unit tests for the compiler core.
- `examples`: small PyBoardX programs.

## IR Model

The MVP IR is small and explicit:

- `ComponentRef`: a component kind and pin.
- `ConstructComponent`: records named component construction such as `led = LED(2)`.
- `CallMethod`: records side-effecting calls such as `LED(2).on()`.
- `AssignFromCall`: records expressions such as `pressed = button.is_pressed()`.
- `Program`: ordered statements.

This is deliberately not an AST. The parser owns source-shape concerns, and generators consume normalized semantic operations.

## Parser Design

`parser::Parser` accepts a strict Python-like subset:

- import lines: `from pyboardx import LED`
- component construction: `name = LED(pin)` and `name = Button(pin)`
- inline calls: `LED(pin).on()`, `LED(pin).off()`, `Button(pin).is_pressed()`
- variable calls: `led.on()`, `led.off()`, `button.is_pressed()`

The parser maintains a symbol table so variable calls resolve to component refs. Invalid component methods and unknown variables become diagnostics.

## Target Generators

`targets::CodeGenerator` is the polymorphic backend interface. `ArduinoGenerator` and `Esp32Generator` are separate classes because their build/upload and future runtime requirements will diverge, even though the MVP code shape is Arduino-compatible for both.

`make_generator(Target)` is the backend factory. Unsupported designed targets fail clearly instead of silently generating wrong firmware.

## Python Bindings

`bindings/python/bindings.cpp` exposes:

- `compile(source, target) -> str`
- `Target`
- `CompileError`

The CLI calls the same native compiler surface, keeping command-line behavior and library behavior aligned.

## SOLID Notes

- Single responsibility: parser parses, IR stores semantics, generators emit target code, CLI orchestrates files/toolchains.
- Open/closed: adding a target means adding a `CodeGenerator` implementation and registering it in the factory.
- Interface segregation: generators depend only on `ir::Program`, not parser internals.
- Dependency inversion: Python and CLI depend on the compiler API, not concrete parser/generator implementations.
