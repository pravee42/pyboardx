#pragma once

#include "pyboardx/ir/IR.hpp"
#include "pyboardx/targets/Target.hpp"

#include <memory>
#include <string>

namespace pyboardx::targets {

class CodeGenerator {
public:
    virtual ~CodeGenerator() = default;

    [[nodiscard]] virtual Target target() const noexcept = 0;
    [[nodiscard]] virtual std::string generate(const ir::Program& program) const = 0;
};

[[nodiscard]] std::unique_ptr<CodeGenerator> make_generator(Target target);
[[nodiscard]] std::string generate_for_target(const ir::Program& program, Target target);

} // namespace pyboardx::targets
