#include "pyboardx/diagnostics/Diagnostic.hpp"

#include <sstream>

namespace pyboardx::diagnostics {

namespace {

[[nodiscard]] const char* severity_name(Severity severity) {
    switch (severity) {
    case Severity::Info:
        return "info";
    case Severity::Warning:
        return "warning";
    case Severity::Error:
        return "error";
    }
    return "error";
}

} // namespace

void DiagnosticBag::report(Severity severity, SourceLocation location, std::string message) {
    diagnostics_.push_back(Diagnostic{severity, location, std::move(message)});
}

void DiagnosticBag::error(SourceLocation location, std::string message) {
    report(Severity::Error, location, std::move(message));
}

bool DiagnosticBag::has_errors() const {
    for (const auto& diagnostic : diagnostics_) {
        if (diagnostic.severity == Severity::Error) {
            return true;
        }
    }
    return false;
}

const std::vector<Diagnostic>& DiagnosticBag::all() const noexcept {
    return diagnostics_;
}

std::string DiagnosticBag::format() const {
    std::ostringstream output;
    for (const auto& diagnostic : diagnostics_) {
        output << diagnostic.location.line << ':' << diagnostic.location.column << ": "
               << severity_name(diagnostic.severity) << ": " << diagnostic.message << '\n';
    }
    return output.str();
}

} // namespace pyboardx::diagnostics
