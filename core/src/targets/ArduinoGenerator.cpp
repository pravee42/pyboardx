#include "pyboardx/targets/ArduinoGenerator.hpp"

#include "GeneratorSupport.hpp"

namespace pyboardx::targets {

Target ArduinoGenerator::target() const noexcept {
    return Target::ArduinoUno;
}

std::string ArduinoGenerator::generate(const ir::Program& program) const {
    return wrap_arduino_program(program);
}

} // namespace pyboardx::targets
