#include "pyboardx/parser/Parser.hpp"

#include <algorithm>
#include <charconv>
#include <cctype>
#include <cmath>
#include <sstream>
#include <system_error>

namespace pyboardx::parser {

namespace {

[[nodiscard]] std::string_view trim(std::string_view value) {
    while (!value.empty() && std::isspace(static_cast<unsigned char>(value.front())) != 0) {
        value.remove_prefix(1);
    }
    while (!value.empty() && std::isspace(static_cast<unsigned char>(value.back())) != 0) {
        value.remove_suffix(1);
    }
    return value;
}

[[nodiscard]] bool starts_with(std::string_view value, std::string_view prefix) {
    return value.size() >= prefix.size() && value.substr(0, prefix.size()) == prefix;
}

[[nodiscard]] bool is_identifier(std::string_view value) {
    if (value.empty()) {
        return false;
    }
    const auto first = static_cast<unsigned char>(value.front());
    if (std::isalpha(first) == 0 && value.front() != '_') {
        return false;
    }
    return std::all_of(value.begin() + 1, value.end(), [](char c) {
        const auto ch = static_cast<unsigned char>(c);
        return std::isalnum(ch) != 0 || c == '_';
    });
}

[[nodiscard]] bool parse_int32(std::string_view text, std::int32_t& value) {
    text = trim(text);
    if (text.empty()) {
        return false;
    }

    std::int32_t parsed{};
    const auto* begin = text.data();
    const auto* end = text.data() + text.size();
    const auto result = std::from_chars(begin, end, parsed);
    if (result.ec != std::errc{} || result.ptr != end || parsed < 0) {
        return false;
    }

    value = parsed;
    return true;
}

[[nodiscard]] bool parse_seconds_as_milliseconds(std::string_view text, std::int32_t& milliseconds) {
    text = trim(text);
    if (text.empty()) {
        return false;
    }

    double seconds{};
    const auto* begin = text.data();
    const auto* end = text.data() + text.size();
    const auto result = std::from_chars(begin, end, seconds);
    if (result.ec != std::errc{} || result.ptr != end || seconds < 0.0) {
        return false;
    }

    milliseconds = static_cast<std::int32_t>(std::llround(seconds * 1000.0));
    return true;
}

[[nodiscard]] bool parse_method(std::string_view text, ir::MethodKind& method) {
    text = trim(text);
    if (text == "on()") {
        method = ir::MethodKind::On;
        return true;
    }
    if (text == "off()") {
        method = ir::MethodKind::Off;
        return true;
    }
    if (text == "is_pressed()") {
        method = ir::MethodKind::IsPressed;
        return true;
    }
    return false;
}

[[nodiscard]] bool methods_match(ir::ComponentKind component, ir::MethodKind method) {
    if (component == ir::ComponentKind::Led) {
        return method == ir::MethodKind::On || method == ir::MethodKind::Off;
    }
    if (component == ir::ComponentKind::Button) {
        return method == ir::MethodKind::IsPressed;
    }
    return false;
}

} // namespace

Parser::Parser(std::string source)
    : source_(std::move(source)) {}

ir::Program Parser::parse() {
    ir::Program program;
    std::istringstream stream(source_);
    std::string line;
    std::size_t line_number = 1;
    bool in_forever_loop = false;

    while (std::getline(stream, line)) {
        const bool is_indented = !line.empty() && std::isspace(static_cast<unsigned char>(line.front())) != 0;
        auto view = trim(line);
        if (!is_indented && in_forever_loop) {
            in_forever_loop = false;
        }

        if (view.empty() || starts_with(view, "#") || starts_with(view, "from pyboardx import") || starts_with(view, "import ")) {
            ++line_number;
            continue;
        }

        const diagnostics::SourceLocation location{line_number, 1};
        if (view == "while True:") {
            in_forever_loop = true;
            ++line_number;
            continue;
        }

        if (in_forever_loop) {
            ir::Program loop_program;
            (void)parse_statement(view, location, loop_program);
            for (const auto& statement : loop_program.statements()) {
                program.add_loop_statement(statement);
            }
        } else {
            (void)parse_statement(view, location, program);
        }
        ++line_number;
    }

    return program;
}

const diagnostics::DiagnosticBag& Parser::diagnostics() const noexcept {
    return diagnostics_;
}

bool Parser::parse_statement(std::string_view line, diagnostics::SourceLocation location, ir::Program& program) {
    if (parse_delay(line, location, program)) {
        return true;
    }
    if (line.find('=') != std::string_view::npos) {
        return parse_assignment(line, location, program);
    }
    return parse_method_call(line, location, program);
}

bool Parser::parse_delay(std::string_view line, diagnostics::SourceLocation location, ir::Program& program) {
    constexpr std::string_view prefix = "time.sleep(";
    if (!starts_with(line, prefix) || !line.ends_with(')')) {
        return false;
    }

    std::int32_t milliseconds{};
    if (!parse_seconds_as_milliseconds(line.substr(prefix.size(), line.size() - prefix.size() - 1), milliseconds)) {
        diagnostics_.error(location, "expected time.sleep(seconds) with a non-negative numeric value");
        return false;
    }

    program.add_statement(ir::Delay{milliseconds});
    return true;
}

bool Parser::parse_assignment(std::string_view line, diagnostics::SourceLocation location, ir::Program& program) {
    const auto equals = line.find('=');
    auto lhs = trim(line.substr(0, equals));
    auto rhs = trim(line.substr(equals + 1));

    if (!is_identifier(lhs)) {
        diagnostics_.error(location, "expected a valid variable name before '='");
        return false;
    }

    ParsedComponent component{};
    if (parse_component_expr(rhs, component)) {
        const auto variable = std::string(lhs);
        const ir::ComponentRef ref{component.kind, component.pin};
        symbols_[variable] = ref;
        program.add_statement(ir::ConstructComponent{variable, ref});
        return true;
    }

    ParsedComponent inline_component{};
    ir::MethodKind method{};
    if (parse_inline_method_call(rhs, inline_component, method)) {
        if (!methods_match(inline_component.kind, method)) {
            diagnostics_.error(location, "method '" + ir::to_string(method) + "' is not supported by " + ir::to_string(inline_component.kind));
            return false;
        }
        program.add_statement(ir::AssignFromCall{std::string(lhs), ir::CallMethod{{inline_component.kind, inline_component.pin}, method}});
        return true;
    }

    std::string variable;
    if (parse_variable_method_call(rhs, variable, method)) {
        const auto symbol = symbols_.find(variable);
        if (symbol == symbols_.end()) {
            diagnostics_.error(location, "unknown variable '" + variable + "'");
            return false;
        }
        if (!methods_match(symbol->second.component, method)) {
            diagnostics_.error(location, "method '" + ir::to_string(method) + "' is not supported by " + ir::to_string(symbol->second.component));
            return false;
        }
        program.add_statement(ir::AssignFromCall{std::string(lhs), ir::CallMethod{symbol->second, method}});
        return true;
    }

    diagnostics_.error(location, "expected component construction or method call assignment");
    return false;
}

bool Parser::parse_method_call(std::string_view line, diagnostics::SourceLocation location, ir::Program& program) {
    ParsedComponent component{};
    ir::MethodKind method{};

    if (parse_inline_method_call(line, component, method)) {
        if (!methods_match(component.kind, method)) {
            diagnostics_.error(location, "method '" + ir::to_string(method) + "' is not supported by " + ir::to_string(component.kind));
            return false;
        }
        program.add_statement(ir::CallMethod{{component.kind, component.pin}, method});
        return true;
    }

    std::string variable;
    if (parse_variable_method_call(line, variable, method)) {
        const auto symbol = symbols_.find(variable);
        if (symbol == symbols_.end()) {
            diagnostics_.error(location, "unknown variable '" + variable + "'");
            return false;
        }
        if (!methods_match(symbol->second.component, method)) {
            diagnostics_.error(location, "method '" + ir::to_string(method) + "' is not supported by " + ir::to_string(symbol->second.component));
            return false;
        }
        program.add_statement(ir::CallMethod{symbol->second, method});
        return true;
    }

    diagnostics_.error(location, "expected a supported PyBoardX statement");
    return false;
}

bool Parser::parse_component_expr(std::string_view text, ParsedComponent& component) const {
    text = trim(text);
    ir::ComponentKind kind{};
    std::string_view argument;

    if (starts_with(text, "LED(") && text.ends_with(')')) {
        kind = ir::ComponentKind::Led;
        argument = text.substr(4, text.size() - 5);
    } else if (starts_with(text, "Button(") && text.ends_with(')')) {
        kind = ir::ComponentKind::Button;
        argument = text.substr(7, text.size() - 8);
    } else {
        return false;
    }

    std::int32_t pin{};
    if (!parse_int32(argument, pin)) {
        return false;
    }

    component = ParsedComponent{kind, pin};
    return true;
}

bool Parser::parse_variable_method_call(std::string_view line, std::string& variable, ir::MethodKind& method) const {
    const auto dot = line.find('.');
    if (dot == std::string_view::npos) {
        return false;
    }

    auto object = trim(line.substr(0, dot));
    auto method_text = trim(line.substr(dot + 1));
    if (!is_identifier(object) || !parse_method(method_text, method)) {
        return false;
    }

    variable = std::string(object);
    return true;
}

bool Parser::parse_inline_method_call(std::string_view line, ParsedComponent& component, ir::MethodKind& method) const {
    const auto dot = line.find(").");
    if (dot == std::string_view::npos) {
        return false;
    }

    const auto component_text = line.substr(0, dot + 1);
    const auto method_text = line.substr(dot + 2);
    return parse_component_expr(component_text, component) && parse_method(method_text, method);
}

} // namespace pyboardx::parser
