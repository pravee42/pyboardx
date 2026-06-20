#include "pyboardx/ir/IR.hpp"

namespace pyboardx::ir {

void Program::add_statement(Statement statement) {
    statements_.push_back(std::move(statement));
}

void Program::add_loop_statement(Statement statement) {
    loop_statements_.push_back(std::move(statement));
}

const std::vector<Statement>& Program::statements() const noexcept {
    return statements_;
}

const std::vector<Statement>& Program::loop_statements() const noexcept {
    return loop_statements_;
}

bool Program::empty() const noexcept {
    return statements_.empty() && loop_statements_.empty();
}

std::string to_string(ComponentKind kind) {
    switch (kind) {
    case ComponentKind::Led:
        return "LED";
    case ComponentKind::Button:
        return "Button";
    }
    return "Unknown";
}

std::string to_string(MethodKind kind) {
    switch (kind) {
    case MethodKind::On:
        return "on";
    case MethodKind::Off:
        return "off";
    case MethodKind::IsPressed:
        return "is_pressed";
    }
    return "unknown";
}

} // namespace pyboardx::ir
