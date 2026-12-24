#include "diagnostics/diagnostic.hpp"

#include <ostream>
#include <sstream>
#include <utility>

namespace {

std::string extractSourceLine(const std::string& source, std::size_t offset, std::size_t& lineStartOut) {
    if (source.empty()) {
        lineStartOut = 0;
        return "";
    }

    std::size_t pos = offset;
    if (pos > source.size()) {
        pos = source.size();
    }

    // Walk backward to find the start of the line containing pos.
    // Note: if pos sits directly on '\n' or '\r', we want the line ending there.
    std::size_t lineStart = pos;
    while (lineStart > 0) {
        char prev = source[lineStart - 1];
        if (prev == '\n' || prev == '\r') {
            break;
        }
        --lineStart;
    }

    std::size_t lineEnd = lineStart;
    while (lineEnd < source.size() && source[lineEnd] != '\n' && source[lineEnd] != '\r') {
        ++lineEnd;
    }

    lineStartOut = lineStart;
    return source.substr(lineStart, lineEnd - lineStart);
}

} // namespace

const char* diagnosticSeverityName(DiagnosticSeverity severity) {
    switch (severity) {
        case DiagnosticSeverity::Note:
            return "note";
        case DiagnosticSeverity::Warning:
            return "warning";
        case DiagnosticSeverity::Error:
            return "error";
    }

    return "unknown";
}

void DiagnosticEngine::report(DiagnosticSeverity severity,
                              std::string phase,
                              std::string message,
                              SourceLocation location) {
    if (severity == DiagnosticSeverity::Error) {
        ++numErrors;
    } else if (severity == DiagnosticSeverity::Warning) {
        ++numWarnings;
    }

    entries.push_back(Diagnostic{
        severity,
        std::move(phase),
        std::move(message),
        location,
    });
}

void DiagnosticEngine::note(std::string phase, std::string message, SourceLocation location) {
    report(DiagnosticSeverity::Note, std::move(phase), std::move(message), location);
}

void DiagnosticEngine::warning(std::string phase, std::string message, SourceLocation location) {
    report(DiagnosticSeverity::Warning, std::move(phase), std::move(message), location);
}

void DiagnosticEngine::error(std::string phase, std::string message, SourceLocation location) {
    report(DiagnosticSeverity::Error, std::move(phase), std::move(message), location);
}

bool DiagnosticEngine::hasErrors() const {
    return numErrors > 0;
}

std::size_t DiagnosticEngine::errorCount() const {
    return numErrors;
}

std::size_t DiagnosticEngine::warningCount() const {
    return numWarnings;
}

const std::vector<Diagnostic>& DiagnosticEngine::diagnostics() const {
    return entries;
}

void DiagnosticEngine::clear() {
    entries.clear();
    numErrors = 0;
    numWarnings = 0;
}

std::string DiagnosticEngine::formatDiagnostic(const Diagnostic& diag,
                                               const std::string& filename,
                                               const std::string& source) const {
    std::ostringstream out;

    if (!filename.empty()) {
        out << filename << ':';
    }
    out << diag.location.line << ':' << diag.location.column << ": "
        << diagnosticSeverityName(diag.severity);

    if (!diag.phase.empty()) {
        out << " [" << diag.phase << ']';
    }

    out << ": " << diag.message;

    if (!source.empty()) {
        std::size_t lineStart = 0;
        std::string lineText = extractSourceLine(source, diag.location.offset, lineStart);

        out << '\n' << "    " << lineText << '\n' << "    ";

        std::size_t caretOffset = 0;
        if (diag.location.offset >= lineStart) {
            caretOffset = diag.location.offset - lineStart;
        }
        if (caretOffset > lineText.size()) {
            caretOffset = lineText.size();
        }

        for (std::size_t i = 0; i < caretOffset; ++i) {
            out << (lineText[i] == '\t' ? '\t' : ' ');
        }
        out << '^';
    }

    return out.str();
}

void DiagnosticEngine::printAll(std::ostream& out,
                                const std::string& filename,
                                const std::string& source) const {
    for (const Diagnostic& diag : entries) {
        out << formatDiagnostic(diag, filename, source) << '\n';
    }
}
