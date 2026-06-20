#pragma once

#include "pyboardx/targets/CodeGenerator.hpp"

namespace pyboardx::targets {

class ArduinoGenerator final : public CodeGenerator {
public:
    [[nodiscard]] Target target() const noexcept override;
    [[nodiscard]] std::string generate(const ir::Program& program) const override;
};

} // namespace pyboardx::targets
