#include "lexer/lexer.hpp"

#include <iomanip>
#include <sstream>
#include <string_view>
#include <unordered_map>
#include <utility>

#include "diagnostics/diagnostic.hpp"

namespace {

bool isAsciiDigit(char c) {
    return c >= '0' && c <= '9';
}

bool isOctalDigit(char c) {
    return c >= '0' && c <= '7';
}

bool isHexDigit(char c) {
    return isAsciiDigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
}

bool isAsciiAlpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

bool isAsciiAlphaNum(char c) {
    return isAsciiAlpha(c) || isAsciiDigit(c);
}

bool isWhitespace(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f';
}

bool isValidIntSuffix(std::string_view suffix) {
    if (suffix.empty()) {
        return true;
    }

    return suffix == "u" || suffix == "U" ||
           suffix == "l" || suffix == "L" ||
           suffix == "ll" || suffix == "LL" ||
           suffix == "ul" || suffix == "uL" || suffix == "Ul" || suffix == "UL" ||
           suffix == "lu" || suffix == "lU" || suffix == "Lu" || suffix == "LU" ||
           suffix == "ull" || suffix == "uLL" || suffix == "Ull" || suffix == "ULL" ||
           suffix == "llu" || suffix == "llU" || suffix == "LLu" || suffix == "LLU";
}

bool isValidFloatSuffix(std::string_view suffix) {
    return suffix.empty() || suffix == "f" || suffix == "F" || suffix == "l" || suffix == "L";
}

std::string describeChar(char c) {
    const unsigned char u = static_cast<unsigned char>(c);
    if (u >= 32 && u <= 126) {
        return std::string("'") + c + "'";
    }

    std::ostringstream out;
    out << "0x" << std::uppercase << std::hex << std::setw(2) << std::setfill('0')
        << static_cast<int>(u);
    return out.str();
}

TokenType lookupKeyword(std::string_view lexeme) {
    static const std::unordered_map<std::string_view, TokenType> keywords = {
        {"auto", TokenType::KwAuto},
        {"break", TokenType::KwBreak},
        {"case", TokenType::KwCase},
        {"char", TokenType::KwChar},
        {"const", TokenType::KwConst},
        {"continue", TokenType::KwContinue},
        {"default", TokenType::KwDefault},
        {"do", TokenType::KwDo},
        {"double", TokenType::KwDouble},
        {"else", TokenType::KwElse},
        {"enum", TokenType::KwEnum},
        {"extern", TokenType::KwExtern},
        {"float", TokenType::KwFloat},
        {"for", TokenType::KwFor},
        {"goto", TokenType::KwGoto},
        {"if", TokenType::KwIf},
        {"int", TokenType::KwInt},
        {"long", TokenType::KwLong},
        {"register", TokenType::KwRegister},
        {"restrict", TokenType::KwRestrict},
        {"return", TokenType::KwReturn},
        {"short", TokenType::KwShort},
        {"signed", TokenType::KwSigned},
        {"sizeof", TokenType::KwSizeof},
        {"static", TokenType::KwStatic},
        {"struct", TokenType::KwStruct},
        {"switch", TokenType::KwSwitch},
        {"typedef", TokenType::KwTypedef},
        {"union", TokenType::KwUnion},
        {"unsigned", TokenType::KwUnsigned},
        {"void", TokenType::KwVoid},
        {"volatile", TokenType::KwVolatile},
        {"while", TokenType::KwWhile},
    };

    const auto it = keywords.find(lexeme);
    if (it != keywords.end()) {
        return it->second;
    }

    return TokenType::Identifier;
}

} // namespace

Lexer::Lexer(std::string sourceText, DiagnosticEngine* diagnosticEngine)
    : source(std::move(sourceText)), diagnostics(diagnosticEngine) {}

bool Lexer::hadError() const {
    return hasLexError;
}

bool Lexer::isAtEnd() const {
    return current >= source.size();
}

char Lexer::peek() const {
    if (isAtEnd()) {
        return '\0';
    }
    return source[current];
}

char Lexer::peekNext() const {
    if (current + 1 >= source.size()) {
        return '\0';
    }
    return source[current + 1];
}

char Lexer::advance() {
    const char c = source[current++];
    if (c == '\n') {
        ++line;
        column = 1;
    } else if (c == '\r') {
        if (current < source.size() && source[current] == '\n') {
            ++column;
        } else {
            ++line;
            column = 1;
        }
    } else {
        ++column;
    }
    return c;
}

bool Lexer::match(char expected) {
    if (isAtEnd() || peek() != expected) {
        return false;
    }
    advance();
    return true;
}

SourceLocation Lexer::currentLocation() const {
    return SourceLocation{current, line, column};
}

Token Lexer::makeToken(TokenType type, const SourceLocation& start) const {
    return Token{
        type,
        source.substr(start.offset, current - start.offset),
        start,
    };
}

void Lexer::reportError(const SourceLocation& location, const std::string& message) {
    hasLexError = true;
    if (diagnostics != nullptr) {
        diagnostics->error("lexer", message, location);
    }
}

void Lexer::reportWarning(const SourceLocation& location, const std::string& message) {
    if (diagnostics != nullptr) {
        diagnostics->warning("lexer", message, location);
    }
}

Token Lexer::makeErrorToken(const SourceLocation& start, const std::string& message) {
    reportError(start, message);
    return makeToken(TokenType::Invalid, start);
}

void Lexer::consumeInvalidSuffix() {
    while (!isAtEnd() && isAsciiAlphaNum(peek())) {
        advance();
    }
}

bool Lexer::skipWhitespaceAndComments(Token& errorToken) {
    while (!isAtEnd()) {
        const char c = peek();

        if (isWhitespace(c)) {
            advance();
            continue;
        }

        if (c == '/' && peekNext() == '/') {
            advance();
            advance();
            while (!isAtEnd() && peek() != '\n' && peek() != '\r') {
                advance();
            }
            continue;
        }

        if (c == '/' && peekNext() == '*') {
            const SourceLocation start = currentLocation();
            advance();
            advance();

            bool closed = false;
            while (!isAtEnd()) {
                if (peek() == '*' && peekNext() == '/') {
                    advance();
                    advance();
                    closed = true;
                    break;
                }
                advance();
            }

            if (!closed) {
                errorToken = makeErrorToken(start, "unterminated block comment");
                return false;
            }
            continue;
        }

        break;
    }

    return true;
}

Token Lexer::scanIdentifierOrKeyword(const SourceLocation& start) {
    while (!isAtEnd() && isAsciiAlphaNum(peek())) {
        advance();
    }

    const std::string_view lexeme(source.data() + start.offset, current - start.offset);
    return makeToken(lookupKeyword(lexeme), start);
}

Token Lexer::scanHexNumber(const SourceLocation& start) {
    advance(); // consume 'x' or 'X'

    std::size_t intDigits = 0;
    while (!isAtEnd() && isHexDigit(peek())) {
        advance();
        ++intDigits;
    }

    bool isFloat = false;
    std::size_t fracDigits = 0;
    if (!isAtEnd() && peek() == '.') {
        isFloat = true;
        advance();
        while (!isAtEnd() && isHexDigit(peek())) {
            advance();
            ++fracDigits;
        }
    }

    bool hasBinaryExponent = false;
    if (!isAtEnd() && (peek() == 'p' || peek() == 'P')) {
        isFloat = true;
        hasBinaryExponent = true;
        advance();

        if (!isAtEnd() && (peek() == '+' || peek() == '-')) {
            advance();
        }

        std::size_t expDigits = 0;
        while (!isAtEnd() && isAsciiDigit(peek())) {
            advance();
            ++expDigits;
        }

        if (expDigits == 0) {
            consumeInvalidSuffix();
            return makeErrorToken(start, "exponent has no digits in hexadecimal floating-point literal");
        }
    }

    if (isFloat) {
        if (intDigits + fracDigits == 0) {
            consumeInvalidSuffix();
            return makeErrorToken(start, "invalid hexadecimal floating-point literal");
        }
        if (!hasBinaryExponent) {
            consumeInvalidSuffix();
            return makeErrorToken(start, "hexadecimal floating-point literal requires a binary exponent ('p'/'P')");
        }

        const std::size_t suffixStart = current;
        consumeInvalidSuffix();
        const std::string_view suffix(source.data() + suffixStart, current - suffixStart);
        if (!isValidFloatSuffix(suffix)) {
            return makeErrorToken(start, "invalid suffix '" + std::string(suffix) + "' on floating-point literal");
        }
        return makeToken(TokenType::FloatingLiteral, start);
    }

    if (intDigits == 0) {
        consumeInvalidSuffix();
        return makeErrorToken(start, "invalid hexadecimal literal");
    }

    const std::size_t suffixStart = current;
    consumeInvalidSuffix();
    const std::string_view suffix(source.data() + suffixStart, current - suffixStart);
    if (!isValidIntSuffix(suffix)) {
        return makeErrorToken(start, "invalid suffix or digit '" + std::string(suffix) + "' in hexadecimal literal");
    }
    return makeToken(TokenType::IntegerLiteral, start);
}

Token Lexer::scanNumber(char first, const SourceLocation& start) {
    if (first == '0' && (peek() == 'x' || peek() == 'X')) {
        return scanHexNumber(start);
    }

    bool isFloat = (first == '.');
    bool hasLeadingZero = (first == '0');
    bool hasNonOctalDigit = false;

    if (!isFloat) {
        while (!isAtEnd() && isAsciiDigit(peek())) {
            const char d = advance();
            if (!isOctalDigit(d)) {
                hasNonOctalDigit = true;
            }
        }
    }

    if (!isFloat && !isAtEnd() && peek() == '.') {
        isFloat = true;
        advance();
    }

    if (isFloat) {
        while (!isAtEnd() && isAsciiDigit(peek())) {
            advance();
        }
    }

    if (!isAtEnd() && (peek() == 'e' || peek() == 'E')) {
        isFloat = true;
        advance();

        if (!isAtEnd() && (peek() == '+' || peek() == '-')) {
            advance();
        }

        std::size_t expDigits = 0;
        while (!isAtEnd() && isAsciiDigit(peek())) {
            advance();
            ++expDigits;
        }

        if (expDigits == 0) {
            consumeInvalidSuffix();
            return makeErrorToken(start, "exponent has no digits in floating-point literal");
        }
    }

    const std::size_t suffixStart = current;
    consumeInvalidSuffix();
    const std::string_view suffix(source.data() + suffixStart, current - suffixStart);

    if (isFloat) {
        if (!isValidFloatSuffix(suffix)) {
            return makeErrorToken(start, "invalid suffix '" + std::string(suffix) + "' on floating-point literal");
        }
        return makeToken(TokenType::FloatingLiteral, start);
    }

    if (hasLeadingZero && hasNonOctalDigit) {
        return makeErrorToken(start, "invalid digit in octal literal");
    }

    if (!isValidIntSuffix(suffix)) {
        return makeErrorToken(start, "invalid suffix '" + std::string(suffix) + "' on integer literal");
    }

    return makeToken(TokenType::IntegerLiteral, start);
}

bool Lexer::consumeEscapeSequence(const SourceLocation& escapeLoc) {
    if (isAtEnd()) {
        return false;
    }

    const char c = advance();
    switch (c) {
        case '\'':
        case '"':
        case '?':
        case '\\':
        case 'a':
        case 'b':
        case 'f':
        case 'n':
        case 'r':
        case 't':
        case 'v':
            return true;

        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
            // Up to 2 more octal digits (3 total).
            for (int i = 0; i < 2 && !isAtEnd() && isOctalDigit(peek()); ++i) {
                advance();
            }
            return true;

        case 'x': {
            std::size_t hexCount = 0;
            while (!isAtEnd() && isHexDigit(peek())) {
                advance();
                ++hexCount;
            }
            if (hexCount == 0) {
                reportError(escapeLoc, "hex escape sequence has no digits");
                return false;
            }
            return true;
        }

        default:
            reportError(escapeLoc, "unknown escape sequence '\\" + std::string(1, c) + "'");
            return false;
    }
}

Token Lexer::scanCharLiteral(const SourceLocation& start) {
    std::size_t charCount = 0;
    bool localError = false;

    if (!isAtEnd() && peek() == '\'') {
        advance();
        return makeErrorToken(start, "empty character literal");
    }

    while (!isAtEnd() && peek() != '\'' && peek() != '\n' && peek() != '\r') {
        if (peek() == '\\') {
            const SourceLocation escLoc = currentLocation();
            advance();
            if (isAtEnd() || peek() == '\n' || peek() == '\r') {
                return makeErrorToken(start, "unterminated character literal");
            }
            if (!consumeEscapeSequence(escLoc)) {
                localError = true;
            }
        } else {
            advance();
        }
        ++charCount;
    }

    if (isAtEnd() || peek() != '\'') {
        return makeErrorToken(start, "unterminated character literal");
    }

    advance(); // consume closing '\''

    if (localError) {
        return makeToken(TokenType::Invalid, start);
    }

    if (charCount > 1) {
        reportWarning(start, "multi-character character literal");
    }

    return makeToken(TokenType::CharacterLiteral, start);
}

Token Lexer::scanStringLiteral(const SourceLocation& start) {
    bool localError = false;

    while (!isAtEnd() && peek() != '"' && peek() != '\n' && peek() != '\r') {
        if (peek() == '\\') {
            const SourceLocation escLoc = currentLocation();
            advance();
            if (isAtEnd() || peek() == '\n' || peek() == '\r') {
                return makeErrorToken(start, "unterminated string literal");
            }
            if (!consumeEscapeSequence(escLoc)) {
                localError = true;
            }
        } else {
            advance();
        }
    }

    if (isAtEnd() || peek() != '"') {
        return makeErrorToken(start, "unterminated string literal");
    }

    advance(); // consume closing '"'

    if (localError) {
        return makeToken(TokenType::Invalid, start);
    }

    return makeToken(TokenType::StringLiteral, start);
}

Token Lexer::nextToken() {
    Token commentError;
    if (!skipWhitespaceAndComments(commentError)) {
        return commentError;
    }

    if (isAtEnd()) {
        return Token{TokenType::EndOfFile, "", currentLocation()};
    }

    const SourceLocation start = currentLocation();
    const char c = advance();

    if (isAsciiAlpha(c)) {
        return scanIdentifierOrKeyword(start);
    }

    if (isAsciiDigit(c) || (c == '.' && isAsciiDigit(peek()))) {
        return scanNumber(c, start);
    }

    if (c == '\'') {
        return scanCharLiteral(start);
    }

    if (c == '"') {
        return scanStringLiteral(start);
    }

    switch (c) {
        // Operators
        case '+':
            if (match('+')) return makeToken(TokenType::PlusPlus, start);
            if (match('=')) return makeToken(TokenType::PlusEqual, start);
            return makeToken(TokenType::Plus, start);

        case '-':
            if (match('-')) return makeToken(TokenType::MinusMinus, start);
            if (match('=')) return makeToken(TokenType::MinusEqual, start);
            if (match('>')) return makeToken(TokenType::Arrow, start);
            return makeToken(TokenType::Minus, start);

        case '*':
            if (match('=')) return makeToken(TokenType::StarEqual, start);
            return makeToken(TokenType::Star, start);

        case '/':
            if (match('=')) return makeToken(TokenType::SlashEqual, start);
            return makeToken(TokenType::Slash, start);

        case '%':
            if (match('=')) return makeToken(TokenType::PercentEqual, start);
            return makeToken(TokenType::Percent, start);

        case '=':
            if (match('=')) return makeToken(TokenType::EqualEqual, start);
            return makeToken(TokenType::Equal, start);

        case '!':
            if (match('=')) return makeToken(TokenType::NotEqual, start);
            return makeToken(TokenType::LogicalNot, start);

        case '<':
            if (match('<')) {
                if (match('=')) return makeToken(TokenType::LeftShiftEqual, start);
                return makeToken(TokenType::LeftShift, start);
            }
            if (match('=')) return makeToken(TokenType::LessEqual, start);
            return makeToken(TokenType::Less, start);

        case '>':
            if (match('>')) {
                if (match('=')) return makeToken(TokenType::RightShiftEqual, start);
                return makeToken(TokenType::RightShift, start);
            }
            if (match('=')) return makeToken(TokenType::GreaterEqual, start);
            return makeToken(TokenType::Greater, start);

        case '&':
            if (match('&')) return makeToken(TokenType::LogicalAnd, start);
            if (match('=')) return makeToken(TokenType::AndEqual, start);
            return makeToken(TokenType::BitwiseAnd, start);

        case '|':
            if (match('|')) return makeToken(TokenType::LogicalOr, start);
            if (match('=')) return makeToken(TokenType::OrEqual, start);
            return makeToken(TokenType::BitwiseOr, start);

        case '^':
            if (match('=')) return makeToken(TokenType::XorEqual, start);
            return makeToken(TokenType::BitwiseXor, start);

        case '~':
            return makeToken(TokenType::BitwiseNot, start);

        // Punctuation
        case '(':
            return makeToken(TokenType::LeftParen, start);
        case ')':
            return makeToken(TokenType::RightParen, start);
        case '{':
            return makeToken(TokenType::LeftBrace, start);
        case '}':
            return makeToken(TokenType::RightBrace, start);
        case '[':
            return makeToken(TokenType::LeftBracket, start);
        case ']':
            return makeToken(TokenType::RightBracket, start);
        case ',':
            return makeToken(TokenType::Comma, start);
        case ';':
            return makeToken(TokenType::Semicolon, start);
        case ':':
            return makeToken(TokenType::Colon, start);
        case '?':
            return makeToken(TokenType::Question, start);
        case '.':
            return makeToken(TokenType::Dot, start);

        default:
            return makeErrorToken(start, "unexpected character " + describeChar(c));
    }
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    while (true) {
        Token token = nextToken();
        const bool isEof = (token.type == TokenType::EndOfFile);
        tokens.push_back(std::move(token));
        if (isEof) {
            break;
        }
    }
    return tokens;
}
