#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace pyboardx::diagnostics {

enum class Severity {
    Info,
    Warning,
    Error,
};

struct SourceLocation {
    std::size_t line{1};
    std::size_t column{1};
};

struct Diagnostic {
    Severity severity{Severity::Error};
    SourceLocation location{};
    std::string message;
};

class DiagnosticBag {
public:
    void report(Severity severity, SourceLocation location, std::string message);
    void error(SourceLocation location, std::string message);

    [[nodiscard]] bool has_errors() const;
    [[nodiscard]] const std::vector<Diagnostic>& all() const noexcept;
    [[nodiscard]] std::string format() const;

private:
    std::vector<Diagnostic> diagnostics_;
};

} // namespace pyboardx::diagnostics
