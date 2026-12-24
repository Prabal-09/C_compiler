#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "diagnostics/diagnostic.hpp"
#include "lexer/lexer.hpp"
#include "lexer/source_file.hpp"
#include "lexer/token.hpp"

namespace {

std::string escapeForDisplay(const std::string& text) {
    std::ostringstream out;
    for (char c : text) {
        const unsigned char u = static_cast<unsigned char>(c);
        switch (c) {
            case '\\': out << "\\\\"; break;
            case '"':  out << "\\\""; break;
            case '\n': out << "\\n";  break;
            case '\r': out << "\\r";  break;
            case '\t': out << "\\t";  break;
            default:
                if (u >= 32 && u <= 126) {
                    out << c;
                } else {
                    out << "\\x" << std::uppercase << std::hex
                        << std::setw(2) << std::setfill('0')
                        << static_cast<int>(u) << std::dec;
                }
                break;
        }
    }
    return out.str();
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: ccompiler <source-file.c>\n";
        return 1;
    }

    const std::string filename = argv[1];
    std::string source;
    std::string readError;
    if (!readSourceFile(filename, source, readError)) {
        std::cerr << "error: " << readError << '\n';
        return 1;
    }

    DiagnosticEngine diagnostics;
    Lexer lexer(source, &diagnostics);
    const std::vector<Token> tokens = lexer.tokenize();

    for (const Token& token : tokens) {
        std::cout << '[' << token.location.line << ':' << token.location.column
                  << " @" << token.location.offset << "] "
                  << tokenTypeName(token.type) << " \""
                  << escapeForDisplay(token.lexeme) << "\"\n";
    }

    if (!diagnostics.diagnostics().empty()) {
        diagnostics.printAll(std::cerr, filename, source);
    }

    return (lexer.hadError() || diagnostics.hasErrors()) ? 1 : 0;
}
