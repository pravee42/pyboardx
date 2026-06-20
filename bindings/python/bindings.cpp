#include "pyboardx/PyBoardX.hpp"

#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;

namespace {

[[nodiscard]] pyboardx::targets::Target parse_target_or_throw(std::string_view target) {
    pyboardx::targets::Target parsed{};
    if (!pyboardx::targets::try_parse_target(target, parsed)) {
        throw std::invalid_argument("unknown target '" + std::string(target) + "'");
    }
    return parsed;
}

} // namespace

PYBIND11_MODULE(_pyboardx_native, module) {
    module.doc() = "Native compiler core for PyBoardX";

    py::register_exception<pyboardx::CompileError>(module, "CompileError");

    py::enum_<pyboardx::targets::Target>(module, "Target")
        .value("ArduinoUno", pyboardx::targets::Target::ArduinoUno)
        .value("Esp32", pyboardx::targets::Target::Esp32)
        .value("RaspberryPiPico", pyboardx::targets::Target::RaspberryPiPico)
        .value("RaspberryPiLinux", pyboardx::targets::Target::RaspberryPiLinux)
        .value("Stm32", pyboardx::targets::Target::Stm32)
        .export_values();

    module.def("compile", [](const std::string& source, const std::string& target) {
        return pyboardx::compile(source, parse_target_or_throw(target));
    }, py::arg("source"), py::arg("target"));

    module.def("target_name", &pyboardx::targets::to_string, py::arg("target"));
}
