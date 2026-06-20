#include "pyboardx/targets/Esp32Generator.hpp"

#include "GeneratorSupport.hpp"

namespace pyboardx::targets {

Target Esp32Generator::target() const noexcept {
    return Target::Esp32;
}

std::string Esp32Generator::generate(const ir::Program& program) const {
    return wrap_arduino_program(program);
}

} // namespace pyboardx::targets
