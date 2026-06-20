#pragma once

#include "pyboardx/targets/CodeGenerator.hpp"

namespace pyboardx::targets {

class Esp32Generator final : public CodeGenerator {
public:
    [[nodiscard]] Target target() const noexcept override;
    [[nodiscard]] std::string generate(const ir::Program& program) const override;
};

} // namespace pyboardx::targets
