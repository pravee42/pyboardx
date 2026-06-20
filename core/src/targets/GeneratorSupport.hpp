#pragma once

#include "pyboardx/ir/IR.hpp"

#include <cstdint>
#include <set>
#include <sstream>
#include <string>
#include <type_traits>
#include <variant>

namespace pyboardx::targets {

struct ArduinoLikeGeneration {
    std::string setup_body;
    std::string loop_body;
};

[[nodiscard]] inline ArduinoLikeGeneration generate_arduino_like_body(const ir::Program& program) {
    std::set<std::int32_t> output_pins;
    std::set<std::int32_t> input_pins;
    std::ostringstream setup_actions;
    std::ostringstream loop_actions;

    const auto emit_call = [&](const ir::CallMethod& call, std::ostream& output) {
        if (call.receiver.component == ir::ComponentKind::Led) {
            output_pins.insert(call.receiver.pin);
            const auto value = call.method == ir::MethodKind::On ? "HIGH" : "LOW";
            output << "    digitalWrite(" << call.receiver.pin << ", " << value << ");\n";
            return;
        }

        if (call.receiver.component == ir::ComponentKind::Button) {
            input_pins.insert(call.receiver.pin);
            output << "    // Button(" << call.receiver.pin << ").is_pressed() maps to digitalRead("
                   << call.receiver.pin << ") == HIGH\n";
        }
    };

    const auto emit_statement = [&](const ir::Statement& statement, std::ostream& actions) {
        std::visit(
            [&](const auto& node) {
                using Node = std::decay_t<decltype(node)>;
                if constexpr (std::is_same_v<Node, ir::ConstructComponent>) {
                    if (node.component.component == ir::ComponentKind::Led) {
                        output_pins.insert(node.component.pin);
                    } else if (node.component.component == ir::ComponentKind::Button) {
                        input_pins.insert(node.component.pin);
                    }
                } else if constexpr (std::is_same_v<Node, ir::CallMethod>) {
                    emit_call(node, actions);
                } else if constexpr (std::is_same_v<Node, ir::AssignFromCall>) {
                    emit_call(node.call, actions);
                } else if constexpr (std::is_same_v<Node, ir::Delay>) {
                    actions << "    delay(" << node.milliseconds << ");\n";
                }
            },
            statement);
    };

    for (const auto& statement : program.statements()) {
        emit_statement(statement, setup_actions);
    }

    for (const auto& statement : program.loop_statements()) {
        emit_statement(statement, loop_actions);
    }

    std::ostringstream setup;
    for (const auto pin : output_pins) {
        setup << "    pinMode(" << pin << ", OUTPUT);\n";
    }
    for (const auto pin : input_pins) {
        setup << "    pinMode(" << pin << ", INPUT);\n";
    }
    setup << setup_actions.str();

    return ArduinoLikeGeneration{setup.str(), loop_actions.str()};
}

[[nodiscard]] inline std::string wrap_arduino_program(const ir::Program& program) {
    const auto generated = generate_arduino_like_body(program);
    std::ostringstream output;
    output << "void setup() {\n";
    output << generated.setup_body;
    output << "}\n\n";
    output << "void loop() {\n";
    output << generated.loop_body;
    output << "}\n";
    return output.str();
}

} // namespace pyboardx::targets
