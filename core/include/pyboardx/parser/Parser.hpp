#pragma once

#include "pyboardx/diagnostics/Diagnostic.hpp"
#include "pyboardx/ir/IR.hpp"

#include <string>
#include <string_view>
#include <unordered_map>

namespace pyboardx::parser {

class Parser {
public:
    explicit Parser(std::string source);

    [[nodiscard]] ir::Program parse();
    [[nodiscard]] const diagnostics::DiagnosticBag& diagnostics() const noexcept;

private:
    struct ParsedComponent {
        ir::ComponentKind kind;
        std::int32_t pin;
    };

    [[nodiscard]] bool parse_statement(std::string_view line, diagnostics::SourceLocation location, ir::Program& program);
    [[nodiscard]] bool parse_assignment(std::string_view line, diagnostics::SourceLocation location, ir::Program& program);
    [[nodiscard]] bool parse_method_call(std::string_view line, diagnostics::SourceLocation location, ir::Program& program);
    [[nodiscard]] bool parse_delay(std::string_view line, diagnostics::SourceLocation location, ir::Program& program);
    [[nodiscard]] bool parse_component_expr(std::string_view text, ParsedComponent& component) const;
    [[nodiscard]] bool parse_variable_method_call(std::string_view line, std::string& variable, ir::MethodKind& method) const;
    [[nodiscard]] bool parse_inline_method_call(std::string_view line, ParsedComponent& component, ir::MethodKind& method) const;

    std::string source_;
    diagnostics::DiagnosticBag diagnostics_;
    std::unordered_map<std::string, ir::ComponentRef> symbols_;
};

} // namespace pyboardx::parser
