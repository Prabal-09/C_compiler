#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "lexer/token.hpp"

class DiagnosticEngine;

class Lexer {
    public:
        explicit Lexer(std::string sourceText, DiagnosticEngine* diagnosticEngine = nullptr);

        Token nextToken();
        std::vector<Token> tokenize();
        bool hadError() const;

    private:
        std::string source;
        DiagnosticEngine* diagnostics = nullptr;
        bool hasLexError = false;

        std::size_t current = 0;
        std::size_t line = 1;
        std::size_t column = 1;

        bool isAtEnd() const;
        char peek() const;
        char peekNext() const;
        char advance();
        bool match(char expected);

        SourceLocation currentLocation() const;
        Token makeToken(TokenType type, const SourceLocation& start) const;
        Token makeErrorToken(const SourceLocation& start, const std::string& message);
        void reportError(const SourceLocation& location, const std::string& message);
        void reportWarning(const SourceLocation& location, const std::string& message);

        bool skipWhitespaceAndComments(Token& errorToken);
        Token scanIdentifierOrKeyword(const SourceLocation& start);
        Token scanNumber(char first, const SourceLocation& start);
        Token scanHexNumber(const SourceLocation& start);
        Token scanCharLiteral(const SourceLocation& start);
        Token scanStringLiteral(const SourceLocation& start);
        bool consumeEscapeSequence(const SourceLocation& escapeLoc);
        void consumeInvalidSuffix();
};
