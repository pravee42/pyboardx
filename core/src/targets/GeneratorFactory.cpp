#include "pyboardx/PyBoardX.hpp"
#include "pyboardx/targets/ArduinoGenerator.hpp"
#include "pyboardx/targets/Esp32Generator.hpp"

#include <algorithm>
#include <cctype>
#include <memory>
#include <stdexcept>

namespace pyboardx::targets {

namespace {

[[nodiscard]] std::string normalized(std::string_view value) {
    std::string result;
    result.reserve(value.size());
    for (const auto c : value) {
        if (c == '-' || c == ' ') {
            result.push_back('_');
        } else {
            result.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
        }
    }
    return result;
}

} // namespace

std::string to_string(Target target) {
    switch (target) {
    case Target::ArduinoUno:
        return "arduino_uno";
    case Target::Esp32:
        return "esp32";
    case Target::RaspberryPiPico:
        return "raspberry_pi_pico";
    case Target::RaspberryPiLinux:
        return "raspberry_pi_linux";
    case Target::Stm32:
        return "stm32";
    }
    return "unknown";
}

bool try_parse_target(std::string_view value, Target& target) {
    const auto key = normalized(value);
    if (key == "arduino" || key == "arduino_uno" || key == "uno") {
        target = Target::ArduinoUno;
        return true;
    }
    if (key == "esp32") {
        target = Target::Esp32;
        return true;
    }
    if (key == "pico" || key == "raspberry_pi_pico" || key == "rp2040") {
        target = Target::RaspberryPiPico;
        return true;
    }
    if (key == "raspberry_pi" || key == "raspberry_pi_linux" || key == "rpi") {
        target = Target::RaspberryPiLinux;
        return true;
    }
    if (key == "stm32") {
        target = Target::Stm32;
        return true;
    }
    return false;
}

std::unique_ptr<CodeGenerator> make_generator(Target target) {
    switch (target) {
    case Target::ArduinoUno:
        return std::make_unique<ArduinoGenerator>();
    case Target::Esp32:
        return std::make_unique<Esp32Generator>();
    case Target::RaspberryPiPico:
    case Target::RaspberryPiLinux:
    case Target::Stm32:
        throw std::invalid_argument("target '" + to_string(target) + "' is designed but not implemented in the MVP");
    }
    throw std::invalid_argument("unknown target");
}

std::string generate_for_target(const ir::Program& program, Target target) {
    return make_generator(target)->generate(program);
}

} // namespace pyboardx::targets

namespace pyboardx {

CompileError::CompileError(const diagnostics::DiagnosticBag& diagnostics)
    : std::runtime_error(diagnostics.format()) {}

ir::Program parse(std::string source) {
    parser::Parser parser(std::move(source));
    auto program = parser.parse();
    if (parser.diagnostics().has_errors()) {
        throw CompileError(parser.diagnostics());
    }
    return program;
}

std::string compile(std::string source, targets::Target target) {
    return targets::generate_for_target(parse(std::move(source)), target);
}

std::string compile(std::string source, std::string_view target) {
    targets::Target parsed_target{};
    if (!targets::try_parse_target(target, parsed_target)) {
        throw std::invalid_argument("unknown target '" + std::string(target) + "'");
    }
    return compile(std::move(source), parsed_target);
}

} // namespace pyboardx
