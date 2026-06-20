# PyBoardX

PyBoardX is a C++ compiler core and Python-facing framework for writing simple Python-like IoT programs and lowering them to board-specific code.

```python
from pyboardx import LED

led = LED(2)
led.on()
```

MVP targets:

- `arduino_uno`
- `esp32`

Designed targets:

- Raspberry Pi Pico
- Raspberry Pi Linux
- STM32

## Build

```bash
cmake -S . -B build -DPYBOARDX_BUILD_PYTHON=OFF
cmake --build build
ctest --test-dir build
```

Enable `PYBOARDX_BUILD_PYTHON=ON` when `pybind11` is installed.

For local CLI development, build the native extension and install the Python
package in editable mode using a virtual environment created with the same
Python interpreter CMake selected:

```bash
cmake -S . -B build-py
cmake --build build-py
/opt/homebrew/Frameworks/Python.framework/Versions/3.14/bin/python3.14 -m venv .venv
.venv/bin/python -m pip install -e .
source .venv/bin/activate
```

After activation, the `pyboardx` command is available on PATH for that shell.

## CLI

```bash
pyboardx build examples/blink.py --target esp32
pyboardx flash --target esp32 --port /dev/ttyUSB0 --fqbn esp32:esp32:esp32
pyboardx run examples/blink.py --target arduino_uno --port /dev/ttyACM0 --fqbn arduino:avr:uno
```

## Architecture

```text
Python API
  -> Python source frontend
  -> C++ compiler core
  -> IR
  -> Target generators
  -> Arduino/ESP32 code
  -> Build and flash orchestration
```

The compiler core is intentionally independent from Python and board toolchains. That keeps parsing, IR validation, and code generation testable in plain C++.
