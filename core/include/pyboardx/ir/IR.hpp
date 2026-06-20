#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <variant>
#include <vector>

namespace pyboardx::ir {

enum class ComponentKind {
    Led,
    Button,
};

enum class MethodKind {
    On,
    Off,
    IsPressed,
};

struct ComponentRef {
    ComponentKind component;
    std::int32_t pin;
};

struct ConstructComponent {
    std::string variable;
    ComponentRef component;
};

struct CallMethod {
    ComponentRef receiver;
    MethodKind method;
};

struct AssignFromCall {
    std::string variable;
    CallMethod call;
};

struct Delay {
    std::int32_t milliseconds;
};

using Statement = std::variant<ConstructComponent, CallMethod, AssignFromCall, Delay>;

class Program {
public:
    void add_statement(Statement statement);
    void add_loop_statement(Statement statement);

    [[nodiscard]] const std::vector<Statement>& statements() const noexcept;
    [[nodiscard]] const std::vector<Statement>& loop_statements() const noexcept;
    [[nodiscard]] bool empty() const noexcept;

private:
    std::vector<Statement> statements_;
    std::vector<Statement> loop_statements_;
};

[[nodiscard]] std::string to_string(ComponentKind kind);
[[nodiscard]] std::string to_string(MethodKind kind);

} // namespace pyboardx::ir
