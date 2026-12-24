#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "diagnostics/diagnostic.hpp"
#include "lexer/lexer.hpp"
#include "lexer/source_file.hpp"
#include "lexer/token.hpp"

namespace {

int gTestsRun = 0;
int gTestsFailed = 0;

struct ExpectedToken {
    TokenType type;
    std::string lexeme;
};

#define CHECK(cond, msg)                                                                 \
    do {                                                                                 \
        ++gTestsRun;                                                                     \
        if (!(cond)) {                                                                   \
            ++gTestsFailed;                                                              \
            std::cerr << "[FAIL] " << __FILE__ << ':' << __LINE__ << ": " << (msg)       \
                      << '\n';                                                           \
        }                                                                                \
    } while (false)

void checkTokenSequence(const std::string& label,
                        const std::string& source,
                        const std::vector<ExpectedToken>& expected,
                        bool expectError = false) {
    DiagnosticEngine diagnostics;
    Lexer lexer(source, &diagnostics);
    const std::vector<Token> actual = lexer.tokenize();

    CHECK(actual.size() == expected.size(),
          label + ": token count mismatch (got " + std::to_string(actual.size()) +
              ", expected " + std::to_string(expected.size()) + ")");

    const std::size_t count = actual.size() < expected.size() ? actual.size() : expected.size();
    for (std::size_t i = 0; i < count; ++i) {
        CHECK(actual[i].type == expected[i].type,
              label + ": token[" + std::to_string(i) + "] type mismatch (got " +
                  tokenTypeName(actual[i].type) + ", expected " +
                  tokenTypeName(expected[i].type) + ")");
        CHECK(actual[i].lexeme == expected[i].lexeme,
              label + ": token[" + std::to_string(i) + "] lexeme mismatch (got \"" +
                  actual[i].lexeme + "\", expected \"" + expected[i].lexeme + "\")");
    }

    CHECK(lexer.hadError() == expectError,
          label + ": lexer.hadError() mismatch");
    CHECK(diagnostics.hasErrors() == expectError,
          label + ": diagnostics.hasErrors() mismatch");
}

void testTokenDefaultsAndNames() {
    SourceLocation loc;
    CHECK(loc.offset == 0 && loc.line == 1 && loc.column == 1,
          "SourceLocation default values should be (0, 1, 1)");

    Token tok;
    CHECK(tok.type == TokenType::Invalid && tok.lexeme.empty(),
          "Token default type should be Invalid with empty lexeme");

    CHECK(std::string(tokenTypeName(TokenType::EndOfFile)) == "EOF", "EndOfFile name");
    CHECK(std::string(tokenTypeName(TokenType::KwCase)) == "KwCase", "KwCase name");
    CHECK(std::string(tokenTypeName(TokenType::Percent)) == "Percent", "Percent name");
    CHECK(std::string(tokenTypeName(TokenType::PercentEqual)) == "PercentEqual", "PercentEqual name");
    CHECK(std::string(tokenTypeName(TokenType::BitwiseNot)) == "BitwiseNot", "BitwiseNot name");
    CHECK(std::string(tokenTypeName(TokenType::Comma)) == "Comma", "Comma name");
    CHECK(std::string(tokenTypeName(TokenType::Colon)) == "Colon", "Colon name");

    const TokenType invalidCast = static_cast<TokenType>(999);
    CHECK(std::string(tokenTypeName(invalidCast)) == "Unknown", "out-of-range cast returns Unknown");
}

void testEmptyAndWhitespace() {
    checkTokenSequence("empty", "", {{TokenType::EndOfFile, ""}});
    checkTokenSequence("whitespace", "   \t\v\f\r\n\r\n  ", {{TokenType::EndOfFile, ""}});
}

void testSourceLocations() {
    // LF, CRLF, and standalone CR line endings.
    const std::string src = "a\nb\r\nc\rd";
    DiagnosticEngine diagnostics;
    Lexer lexer(src, &diagnostics);
    const std::vector<Token> tokens = lexer.tokenize();

    CHECK(!diagnostics.hasErrors(), "locations test should have no errors");
    CHECK(tokens.size() == 5, "locations test token count");
    if (tokens.size() == 5) {
        CHECK(tokens[0].location.offset == 0 && tokens[0].location.line == 1 && tokens[0].location.column == 1, "a location");
        CHECK(tokens[1].location.offset == 2 && tokens[1].location.line == 2 && tokens[1].location.column == 1, "b location");
        CHECK(tokens[2].location.offset == 5 && tokens[2].location.line == 3 && tokens[2].location.column == 1, "c location");
        CHECK(tokens[3].location.offset == 7 && tokens[3].location.line == 4 && tokens[3].location.column == 1, "d location");
        CHECK(tokens[4].type == TokenType::EndOfFile && tokens[4].location.offset == 8 && tokens[4].location.line == 4 && tokens[4].location.column == 2, "EOF location");
    }

    // Multiline block comment updates line/column accurately.
    Lexer cmtLexer("int/* line1\r\nline2 */x");
    const std::vector<Token> cmtTokens = cmtLexer.tokenize();
    CHECK(cmtTokens.size() == 3, "comment location token count");
    if (cmtTokens.size() == 3) {
        CHECK(cmtTokens[1].lexeme == "x", "token after multiline comment");
        CHECK(cmtTokens[1].location.line == 2 && cmtTokens[1].location.column == 9,
              "x line/col after multiline comment");
        CHECK(cmtTokens[2].type == TokenType::EndOfFile &&
              cmtTokens[2].location.line == 2 && cmtTokens[2].location.column == 10,
              "EOF line/col after multiline comment");
    }
}

void testKeywordsAndIdentifiers() {
    const std::string src =
        "auto break case char const continue default do double else enum extern "
        "float for goto if int long register restrict return short signed sizeof "
        "static struct switch typedef union unsigned void volatile while "
        "integer return0 _int CASE while_loop _";

    checkTokenSequence("keywords_and_identifiers", src, {
        {TokenType::KwAuto, "auto"},
        {TokenType::KwBreak, "break"},
        {TokenType::KwCase, "case"},
        {TokenType::KwChar, "char"},
        {TokenType::KwConst, "const"},
        {TokenType::KwContinue, "continue"},
        {TokenType::KwDefault, "default"},
        {TokenType::KwDo, "do"},
        {TokenType::KwDouble, "double"},
        {TokenType::KwElse, "else"},
        {TokenType::KwEnum, "enum"},
        {TokenType::KwExtern, "extern"},
        {TokenType::KwFloat, "float"},
        {TokenType::KwFor, "for"},
        {TokenType::KwGoto, "goto"},
        {TokenType::KwIf, "if"},
        {TokenType::KwInt, "int"},
        {TokenType::KwLong, "long"},
        {TokenType::KwRegister, "register"},
        {TokenType::KwRestrict, "restrict"},
        {TokenType::KwReturn, "return"},
        {TokenType::KwShort, "short"},
        {TokenType::KwSigned, "signed"},
        {TokenType::KwSizeof, "sizeof"},
        {TokenType::KwStatic, "static"},
        {TokenType::KwStruct, "struct"},
        {TokenType::KwSwitch, "switch"},
        {TokenType::KwTypedef, "typedef"},
        {TokenType::KwUnion, "union"},
        {TokenType::KwUnsigned, "unsigned"},
        {TokenType::KwVoid, "void"},
        {TokenType::KwVolatile, "volatile"},
        {TokenType::KwWhile, "while"},
        {TokenType::Identifier, "integer"},
        {TokenType::Identifier, "return0"},
        {TokenType::Identifier, "_int"},
        {TokenType::Identifier, "CASE"},
        {TokenType::Identifier, "while_loop"},
        {TokenType::Identifier, "_"},
        {TokenType::EndOfFile, ""},
    });
}

void testIntegerLiterals() {
    checkTokenSequence("integer_literals",
        "0 42 12345 00 07 0755 0x0 0xFF 0X1a2B "
        "1u 1U 1l 1L 1ll 1LL 1ul 1UL 1lu 1LU 1ull 1ULL 1llu 1LLU 0x10ULL",
        {
            {TokenType::IntegerLiteral, "0"},
            {TokenType::IntegerLiteral, "42"},
            {TokenType::IntegerLiteral, "12345"},
            {TokenType::IntegerLiteral, "00"},
            {TokenType::IntegerLiteral, "07"},
            {TokenType::IntegerLiteral, "0755"},
            {TokenType::IntegerLiteral, "0x0"},
            {TokenType::IntegerLiteral, "0xFF"},
            {TokenType::IntegerLiteral, "0X1a2B"},
            {TokenType::IntegerLiteral, "1u"},
            {TokenType::IntegerLiteral, "1U"},
            {TokenType::IntegerLiteral, "1l"},
            {TokenType::IntegerLiteral, "1L"},
            {TokenType::IntegerLiteral, "1ll"},
            {TokenType::IntegerLiteral, "1LL"},
            {TokenType::IntegerLiteral, "1ul"},
            {TokenType::IntegerLiteral, "1UL"},
            {TokenType::IntegerLiteral, "1lu"},
            {TokenType::IntegerLiteral, "1LU"},
            {TokenType::IntegerLiteral, "1ull"},
            {TokenType::IntegerLiteral, "1ULL"},
            {TokenType::IntegerLiteral, "1llu"},
            {TokenType::IntegerLiteral, "1LLU"},
            {TokenType::IntegerLiteral, "0x10ULL"},
            {TokenType::EndOfFile, ""},
        });

    // In C, 'e' in hex is a hex digit, so 0x1e+2 is three tokens: 0x1e, +, 2.
    checkTokenSequence("hex_plus_boundary", "0x1e+2", {
        {TokenType::IntegerLiteral, "0x1e"},
        {TokenType::Plus, "+"},
        {TokenType::IntegerLiteral, "2"},
        {TokenType::EndOfFile, ""},
    });
}

void testFloatingLiterals() {
    checkTokenSequence("floating_literals",
        "0.0 3.14 .5 1. 1e5 1E-5 2.5e+10 1.5f 1.5F 1.5l 1.5L "
        "0.5 0e0 08.5 09e1 0x1.fp3 0x1p-2 0x1.p+0f 0x.8p1",
        {
            {TokenType::FloatingLiteral, "0.0"},
            {TokenType::FloatingLiteral, "3.14"},
            {TokenType::FloatingLiteral, ".5"},
            {TokenType::FloatingLiteral, "1."},
            {TokenType::FloatingLiteral, "1e5"},
            {TokenType::FloatingLiteral, "1E-5"},
            {TokenType::FloatingLiteral, "2.5e+10"},
            {TokenType::FloatingLiteral, "1.5f"},
            {TokenType::FloatingLiteral, "1.5F"},
            {TokenType::FloatingLiteral, "1.5l"},
            {TokenType::FloatingLiteral, "1.5L"},
            {TokenType::FloatingLiteral, "0.5"},
            {TokenType::FloatingLiteral, "0e0"},
            {TokenType::FloatingLiteral, "08.5"},
            {TokenType::FloatingLiteral, "09e1"},
            {TokenType::FloatingLiteral, "0x1.fp3"},
            {TokenType::FloatingLiteral, "0x1p-2"},
            {TokenType::FloatingLiteral, "0x1.p+0f"},
            {TokenType::FloatingLiteral, "0x.8p1"},
            {TokenType::EndOfFile, ""},
        });
}

void testCharAndStringLiterals() {
    checkTokenSequence("char_literals",
        R"('a' '0' '\n' '\\' '\'' '\0' '\123' '\x41')",
        {
            {TokenType::CharacterLiteral, "'a'"},
            {TokenType::CharacterLiteral, "'0'"},
            {TokenType::CharacterLiteral, R"('\n')"},
            {TokenType::CharacterLiteral, R"('\\')"},
            {TokenType::CharacterLiteral, R"('\'')"},
            {TokenType::CharacterLiteral, R"('\0')"},
            {TokenType::CharacterLiteral, R"('\123')"},
            {TokenType::CharacterLiteral, R"('\x41')"},
            {TokenType::EndOfFile, ""},
        });

    // Multi-character literal emits a warning, not an error.
    {
        DiagnosticEngine diagnostics;
        Lexer lexer("'ab'", &diagnostics);
        const auto tokens = lexer.tokenize();
        CHECK(tokens.size() == 2 && tokens[0].type == TokenType::CharacterLiteral,
              "multi-char literal stays CharacterLiteral");
        CHECK(!lexer.hadError() && !diagnostics.hasErrors(),
              "multi-char literal is not an error");
        CHECK(diagnostics.warningCount() == 1,
              "multi-char literal emits one warning");
    }

    checkTokenSequence("string_literals",
        R"("" "hello" "a\nb\tc" "quote: \" \\ \? \x41 \101" "\1234" "\x41g")",
        {
            {TokenType::StringLiteral, R"("")"},
            {TokenType::StringLiteral, R"("hello")"},
            {TokenType::StringLiteral, R"("a\nb\tc")"},
            {TokenType::StringLiteral, R"("quote: \" \\ \? \x41 \101")"},
            {TokenType::StringLiteral, R"("\1234")"},
            {TokenType::StringLiteral, R"("\x41g")"},
            {TokenType::EndOfFile, ""},
        });
}

void testOperatorsAndPunctuation() {
    const std::string src =
        "+ - * / % = == != < <= > >= && ! || & | ^ ~ ++ -- << >> -> "
        "+= -= *= /= %= &= |= ^= <<= >>= "
        "( ) { } [ ] , ; : ? .";

    checkTokenSequence("all_ops_and_punct", src, {
        {TokenType::Plus, "+"},
        {TokenType::Minus, "-"},
        {TokenType::Star, "*"},
        {TokenType::Slash, "/"},
        {TokenType::Percent, "%"},
        {TokenType::Equal, "="},
        {TokenType::EqualEqual, "=="},
        {TokenType::NotEqual, "!="},
        {TokenType::Less, "<"},
        {TokenType::LessEqual, "<="},
        {TokenType::Greater, ">"},
        {TokenType::GreaterEqual, ">="},
        {TokenType::LogicalAnd, "&&"},
        {TokenType::LogicalNot, "!"},
        {TokenType::LogicalOr, "||"},
        {TokenType::BitwiseAnd, "&"},
        {TokenType::BitwiseOr, "|"},
        {TokenType::BitwiseXor, "^"},
        {TokenType::BitwiseNot, "~"},
        {TokenType::PlusPlus, "++"},
        {TokenType::MinusMinus, "--"},
        {TokenType::LeftShift, "<<"},
        {TokenType::RightShift, ">>"},
        {TokenType::Arrow, "->"},
        {TokenType::PlusEqual, "+="},
        {TokenType::MinusEqual, "-="},
        {TokenType::StarEqual, "*="},
        {TokenType::SlashEqual, "/="},
        {TokenType::PercentEqual, "%="},
        {TokenType::AndEqual, "&="},
        {TokenType::OrEqual, "|="},
        {TokenType::XorEqual, "^="},
        {TokenType::LeftShiftEqual, "<<="},
        {TokenType::RightShiftEqual, ">>="},
        {TokenType::LeftParen, "("},
        {TokenType::RightParen, ")"},
        {TokenType::LeftBrace, "{"},
        {TokenType::RightBrace, "}"},
        {TokenType::LeftBracket, "["},
        {TokenType::RightBracket, "]"},
        {TokenType::Comma, ","},
        {TokenType::Semicolon, ";"},
        {TokenType::Colon, ":"},
        {TokenType::Question, "?"},
        {TokenType::Dot, "."},
        {TokenType::EndOfFile, ""},
    });

    // Maximal munch boundaries.
    checkTokenSequence("maximal_munch", "=== &&& ||| a+++++b s.x", {
        {TokenType::EqualEqual, "=="},
        {TokenType::Equal, "="},
        {TokenType::LogicalAnd, "&&"},
        {TokenType::BitwiseAnd, "&"},
        {TokenType::LogicalOr, "||"},
        {TokenType::BitwiseOr, "|"},
        {TokenType::Identifier, "a"},
        {TokenType::PlusPlus, "++"},
        {TokenType::PlusPlus, "++"},
        {TokenType::Plus, "+"},
        {TokenType::Identifier, "b"},
        {TokenType::Identifier, "s"},
        {TokenType::Dot, "."},
        {TokenType::Identifier, "x"},
        {TokenType::EndOfFile, ""},
    });
}

void testComments() {
    checkTokenSequence("comments",
        "int /**/ a; // line comment\n"
        "/* multi\nline */ b /= 2; /*** stars ***/ c // eof comment",
        {
            {TokenType::KwInt, "int"},
            {TokenType::Identifier, "a"},
            {TokenType::Semicolon, ";"},
            {TokenType::Identifier, "b"},
            {TokenType::SlashEqual, "/="},
            {TokenType::IntegerLiteral, "2"},
            {TokenType::Semicolon, ";"},
            {TokenType::Identifier, "c"},
            {TokenType::EndOfFile, ""},
        });

    // Unterminated block comment produces Invalid then EOF (no infinite loop).
    checkTokenSequence("unterminated_block_comment", "x /* never closed", {
        {TokenType::Identifier, "x"},
        {TokenType::Invalid, "/* never closed"},
        {TokenType::EndOfFile, ""},
    }, true);
}

void testInvalidInputsAndRecovery() {
    checkTokenSequence("unexpected_chars", "@ $ ` \\", {
        {TokenType::Invalid, "@"},
        {TokenType::Invalid, "$"},
        {TokenType::Invalid, "`"},
        {TokenType::Invalid, "\\"},
        {TokenType::EndOfFile, ""},
    }, true);

    // High-bit / non-ASCII byte should not trigger UB in character classification.
    const std::string nonAscii = std::string(1, static_cast<char>(0xC3)) + " x";
    checkTokenSequence("non_ascii_byte", nonAscii, {
        {TokenType::Invalid, std::string(1, static_cast<char>(0xC3))},
        {TokenType::Identifier, "x"},
        {TokenType::EndOfFile, ""},
    }, true);

    checkTokenSequence("unterminated_string_eof", R"("hello)", {
        {TokenType::Invalid, R"("hello)"},
        {TokenType::EndOfFile, ""},
    }, true);

    checkTokenSequence("unterminated_string_newline", "\"hello\nint x;", {
        {TokenType::Invalid, "\"hello"},
        {TokenType::KwInt, "int"},
        {TokenType::Identifier, "x"},
        {TokenType::Semicolon, ";"},
        {TokenType::EndOfFile, ""},
    }, true);

    checkTokenSequence("unterminated_char_eof", "'a", {
        {TokenType::Invalid, "'a"},
        {TokenType::EndOfFile, ""},
    }, true);

    checkTokenSequence("empty_char", "'' x", {
        {TokenType::Invalid, "''"},
        {TokenType::Identifier, "x"},
        {TokenType::EndOfFile, ""},
    }, true);

    checkTokenSequence("bad_escapes", R"("\q" "\x" '\z' '\x' ok)", {
        {TokenType::Invalid, R"("\q")"},
        {TokenType::Invalid, R"("\x")"},
        {TokenType::Invalid, R"('\z')"},
        {TokenType::Invalid, R"('\x')"},
        {TokenType::Identifier, "ok"},
        {TokenType::EndOfFile, ""},
    }, true);

    checkTokenSequence("invalid_numbers",
        "08 09 0x 0x1G 123abc 1e 1e+ 1.5ff 1uu 1lL 0x1.5 0x1p 0b10 0x.p1",
        {
            {TokenType::Invalid, "08"},
            {TokenType::Invalid, "09"},
            {TokenType::Invalid, "0x"},
            {TokenType::Invalid, "0x1G"},
            {TokenType::Invalid, "123abc"},
            {TokenType::Invalid, "1e"},
            {TokenType::Invalid, "1e+"},
            {TokenType::Invalid, "1.5ff"},
            {TokenType::Invalid, "1uu"},
            {TokenType::Invalid, "1lL"},
            {TokenType::Invalid, "0x1.5"},
            {TokenType::Invalid, "0x1p"},
            {TokenType::Invalid, "0b10"},
            {TokenType::Invalid, "0x.p1"},
            {TokenType::EndOfFile, ""},
        }, true);

    // Lexer without DiagnosticEngine still records hadError().
    Lexer noDiagLexer("@");
    const auto tokens = noDiagLexer.tokenize();
    CHECK(tokens.size() == 2 && tokens[0].type == TokenType::Invalid,
          "no-diag invalid token");
    CHECK(noDiagLexer.hadError(), "no-diag lexer still sets hadError()");
}

void testDiagnosticsFormatting() {
    DiagnosticEngine engine;
    const std::string src = "int x = @;\nint y = 2;";
    Lexer lexer(src, &engine);
    (void)lexer.tokenize();

    CHECK(engine.errorCount() == 1, "diagnostic error count");
    CHECK(engine.warningCount() == 0, "diagnostic warning count");
    CHECK(engine.hasErrors(), "diagnostic hasErrors");

    const std::string formatted = engine.formatDiagnostic(engine.diagnostics()[0], "test.c", src);
    CHECK(formatted.find("test.c:1:9: error [lexer]: unexpected character '@'") != std::string::npos,
          "formatted diagnostic header");
    CHECK(formatted.find("    int x = @;\n            ^") != std::string::npos,
          "formatted diagnostic caret alignment");

    engine.clear();
    CHECK(!engine.hasErrors() && engine.errorCount() == 0 && engine.diagnostics().empty(),
          "diagnostic clear()");
}

void testSourceFileAndHelloC() {
    std::string content;
    std::string err;
    CHECK(!readSourceFile("does_not_exist_12345.c", content, err),
          "missing file should fail");
    CHECK(!err.empty(), "missing file sets error message");

    CHECK(readSourceFile("examples/hello.c", content, err),
          "examples/hello.c should be readable");
    checkTokenSequence("examples/hello.c", content, {
        {TokenType::KwInt, "int"},
        {TokenType::Identifier, "main"},
        {TokenType::LeftParen, "("},
        {TokenType::RightParen, ")"},
        {TokenType::LeftBrace, "{"},
        {TokenType::KwReturn, "return"},
        {TokenType::IntegerLiteral, "0"},
        {TokenType::Semicolon, ";"},
        {TokenType::RightBrace, "}"},
        {TokenType::EndOfFile, ""},
    });
}

} // namespace

int main() {
    testTokenDefaultsAndNames();
    testEmptyAndWhitespace();
    testSourceLocations();
    testKeywordsAndIdentifiers();
    testIntegerLiterals();
    testFloatingLiterals();
    testCharAndStringLiterals();
    testOperatorsAndPunctuation();
    testComments();
    testInvalidInputsAndRecovery();
    testDiagnosticsFormatting();
    testSourceFileAndHelloC();

    std::cout << "Ran " << gTestsRun << " checks, " << gTestsFailed << " failed.\n";
    return gTestsFailed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
