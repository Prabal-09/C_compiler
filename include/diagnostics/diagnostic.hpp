#pragma once

#include <cstddef>
#include <iosfwd>
#include <string>
#include <vector>

#include "lexer/token.hpp"

enum class DiagnosticSeverity {
    Note,
    Warning,
    Error,
};

struct Diagnostic {
    DiagnosticSeverity severity = DiagnosticSeverity::Error;
    std::string phase;
    std::string message;
    SourceLocation location;
};

const char* diagnosticSeverityName(DiagnosticSeverity severity);

class DiagnosticEngine {
    public:
        void report(DiagnosticSeverity severity,
                    std::string phase,
                    std::string message,
                    SourceLocation location);

        void note(std::string phase, std::string message, SourceLocation location);
        void warning(std::string phase, std::string message, SourceLocation location);
        void error(std::string phase, std::string message, SourceLocation location);

        bool hasErrors() const;
        std::size_t errorCount() const;
        std::size_t warningCount() const;
        const std::vector<Diagnostic>& diagnostics() const;

        void clear();

        std::string formatDiagnostic(const Diagnostic& diag,
                                     const std::string& filename = "",
                                     const std::string& source = "") const;

        void printAll(std::ostream& out,
                      const std::string& filename = "",
                      const std::string& source = "") const;

    private:
        std::vector<Diagnostic> entries;
        std::size_t numErrors = 0;
        std::size_t numWarnings = 0;
};
