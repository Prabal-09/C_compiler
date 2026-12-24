# CCompiler

A C compiler built incrementally from scratch in **C++17** with no external compiler frameworks.

## Pipeline Roadmap

```text
C Source (.c)
  -> Phase 1: Lexical Analysis (complete)
  -> Phase 2: Syntax Analysis (next)
  -> Phase 3: Semantic Analysis
  -> Phase 4: Intermediate Representation (IR)
  -> Phase 5: Code Generation
  -> Phase 6: Optimization
  -> Phase 7: Language Expansion
```

## Project Structure

```text
CCompiler/
├── README.md
├── examples/
│   └── hello.c
├── include/
│   ├── diagnostics/
│   │   └── diagnostic.hpp
│   └── lexer/
│       ├── lexer.hpp
│       ├── source_file.hpp
│       └── token.hpp
├── src/
│   ├── main.cpp
│   ├── diagnostics/
│   │   └── diagnostic.cpp
│   └── lexer/
│       ├── lexer.cpp
│       ├── source_file.cpp
│       └── token.cpp
└── tests/
    ├── lexer_tests/
    │   └── lexer_tests.cpp
    └── parser_tests/
```

## Phase 1 Status: Lexical Analysis & Frontend Foundation

Implemented and tested:

- **Token system** (`include/lexer/token.hpp`, `src/lexer/token.cpp`):
  - Scoped `enum class TokenType` with **85** token types (special tokens, identifiers, literals, 33 keywords, operators, compound assignment operators, punctuation).
  - `SourceLocation` (`offset`, `line`, `column`) with 0-based byte offset and 1-based line/column defaults.
  - Exhaustive `tokenTypeName()` switch without `default:` so `-Wswitch` catches missing mappings at compile time.
- **Diagnostics engine** (`include/diagnostics/diagnostic.hpp`, `src/diagnostics/diagnostic.cpp`):
  - `Note`, `Warning`, and `Error` severities with phase tags (`"lexer"`, ready for `"parser"`, `"semantic"`, etc.).
  - GCC/Clang-style formatted diagnostics with source-line extraction and caret alignment.
- **Lexer** (`include/lexer/lexer.hpp`, `src/lexer/lexer.cpp`):
  - Owns `std::string source` (no dangling-reference traps with temporaries).
  - ASCII-safe character classification (no `<cctype>` UB on high-bit bytes).
  - Accurate `offset`, `line`, and `column` tracking across LF (`\n`), CRLF (`\r\n`), and CR (`\r`).
  - Whitespace, `//` single-line comments, and `/* ... */` block comments (including unterminated comment detection).
  - All 33 keywords currently in `TokenType` and `[A-Za-z_][A-Za-z0-9_]*` identifiers.
  - Decimal, octal, and hexadecimal integer literals with strict C99 integer suffix validation (`u`/`U`/`l`/`L`/`ll`/`LL` combinations).
  - Decimal and hexadecimal floating-point literals with exponent and suffix validation (`f`/`F`/`l`/`L`).
  - Character and string literals with escape sequences (`\'`, `\"`, `\?`, `\\`, `\a`, `\b`, `\f`, `\n`, `\r`, `\t`, `\v`, octal `\[0-7]{1,3}`, hex `\x...`), multi-character constant warnings, and unterminated/invalid escape recovery.
  - All operators and punctuation with maximal-munch matching (`<<=`, `>>=`, `->`, `++`, `--`, `%=`, etc.).
- **Source file reader & CLI driver** (`include/lexer/source_file.hpp`, `src/lexer/source_file.cpp`, `src/main.cpp`):
  - Reads `.c` files in binary mode so byte offsets match disk contents exactly on Windows.
  - Prints the token stream and formatted diagnostics; exits `0` on clean lex, `1` on errors.
- **Unit tests** (`tests/lexer_tests/lexer_tests.cpp`):
  - Self-contained C++17 test runner covering normal, boundary, maximal-munch, line-ending, invalid-input, error-recovery, diagnostic-formatting, and `examples/hello.c` cases.

### Current Known Limitations (Not Yet Implemented)

This is a **Phase 1 frontend foundation**, not full ISO C compatibility yet:

- No preprocessor (`#include`, `#define`, macros, conditional compilation) yet.
- No backslash-newline (`\<newline>`) line splicing yet.
- Additional C99/C11 keywords (`inline`, `_Bool`, `_Complex`, `_Imaginary`, `_Alignas`, etc.) and `...` (`Ellipsis`) are deferred to later phases.
- Universal character names (`\uXXXX`, `\UXXXXXXXX`) and wide/UTF-8 string prefixes (`L""`, `u8""`) are not yet supported.
- No parser, AST, semantic analysis, IR, or code generation yet.

## Build, Test, and Run (Windows PowerShell + MSYS2 `g++`)

```powershell
# Create build directory
New-Item -ItemType Directory -Force -Path build | Out-Null

# Build CLI lexer driver
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Wshadow -Iinclude `
  src/lexer/token.cpp src/lexer/lexer.cpp src/lexer/source_file.cpp `
  src/diagnostics/diagnostic.cpp src/main.cpp -o build/ccompiler.exe

# Build and run Phase 1 unit tests
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Wshadow -Iinclude `
  src/lexer/token.cpp src/lexer/lexer.cpp src/lexer/source_file.cpp `
  src/diagnostics/diagnostic.cpp tests/lexer_tests/lexer_tests.cpp -o build/lexer_tests.exe
.\build\lexer_tests.exe

# Tokenize a C source file
.\build\ccompiler.exe examples/hello.c
```
