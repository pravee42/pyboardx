#pragma once

#include <string>
#include <string_view>

namespace pyboardx::targets {

enum class Target {
    ArduinoUno,
    Esp32,
    RaspberryPiPico,
    RaspberryPiLinux,
    Stm32,
};

[[nodiscard]] std::string to_string(Target target);
[[nodiscard]] bool try_parse_target(std::string_view value, Target& target);

} // namespace pyboardx::targets
