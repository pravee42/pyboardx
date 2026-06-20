#pragma once

#include "pyboardx/diagnostics/Diagnostic.hpp"
#include "pyboardx/ir/IR.hpp"
#include "pyboardx/parser/Parser.hpp"
#include "pyboardx/targets/CodeGenerator.hpp"
#include "pyboardx/targets/Target.hpp"

#include <stdexcept>
#include <string>

namespace pyboardx {

class CompileError final : public std::runtime_error {
public:
    explicit CompileError(const diagnostics::DiagnosticBag& diagnostics);
};

[[nodiscard]] ir::Program parse(std::string source);
[[nodiscard]] std::string compile(std::string source, targets::Target target);
[[nodiscard]] std::string compile(std::string source, std::string_view target);

} // namespace pyboardx
