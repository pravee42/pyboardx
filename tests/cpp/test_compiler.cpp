#include "pyboardx/PyBoardX.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

void assert_contains(const std::string& haystack, const std::string& needle) {
    if (haystack.find(needle) == std::string::npos) {
        std::cerr << "Expected to find:\n" << needle << "\nIn:\n" << haystack << '\n';
        std::abort();
    }
}

void compiles_inline_led_on() {
    const auto output = pyboardx::compile("LED(2).on()\n", "arduino_uno");
    assert_contains(output, "void setup() {");
    assert_contains(output, "    pinMode(2, OUTPUT);");
    assert_contains(output, "    digitalWrite(2, HIGH);");
    assert_contains(output, "void loop() {");
}

void compiles_named_led_calls() {
    const auto output = pyboardx::compile("from pyboardx import LED\n\nled = LED(13)\nled.off()\n", "esp32");
    assert_contains(output, "    pinMode(13, OUTPUT);");
    assert_contains(output, "    digitalWrite(13, LOW);");
}

void compiles_button_read_expression() {
    const auto output = pyboardx::compile("button = Button(4)\npressed = button.is_pressed()\n", "arduino_uno");
    assert_contains(output, "    pinMode(4, INPUT);");
    assert_contains(output, "Button(4).is_pressed() maps to digitalRead(4) == HIGH");
}

void compiles_blink_loop() {
    const auto source =
        "from pyboardx import LED\n"
        "import time\n"
        "\n"
        "while True:\n"
        "    led = LED(2)\n"
        "    led.on()\n"
        "    time.sleep(1)\n"
        "    led.off()\n"
        "    time.sleep(1)\n";

    const auto output = pyboardx::compile(source, "esp32");
    assert_contains(output, "void setup() {\n    pinMode(2, OUTPUT);\n}");
    assert_contains(output, "void loop() {");
    assert_contains(output, "    digitalWrite(2, HIGH);");
    assert_contains(output, "    delay(1000);");
    assert_contains(output, "    digitalWrite(2, LOW);");
}

void rejects_unknown_variable() {
    try {
        (void)pyboardx::compile("led.on()\n", "arduino_uno");
    } catch (const pyboardx::CompileError& error) {
        assert_contains(error.what(), "unknown variable 'led'");
        return;
    }
    std::cerr << "Expected CompileError for unknown variable\n";
    std::abort();
}

void rejects_invalid_method_for_component() {
    try {
        (void)pyboardx::compile("Button(2).on()\n", "arduino_uno");
    } catch (const pyboardx::CompileError& error) {
        assert_contains(error.what(), "method 'on' is not supported by Button");
        return;
    }
    std::cerr << "Expected CompileError for invalid method\n";
    std::abort();
}

} // namespace

int main() {
    compiles_inline_led_on();
    compiles_named_led_calls();
    compiles_button_read_expression();
    compiles_blink_loop();
    rejects_unknown_variable();
    rejects_invalid_method_for_component();

    std::cout << "pyboardx_core_tests passed\n";
    return 0;
}
