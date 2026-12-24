#pragma once

#include <cstddef>
#include <string>

enum class TokenType{
    //Special
    EndOfFile,
    Invalid,

    //Identifiers and Literals
    Identifier, 
    IntegerLiteral,
    FloatingLiteral,
    CharacterLiteral,
    StringLiteral,

    //Keywords
    KwAuto,
    KwBreak,
    KwCase,
    KwChar,
    KwConst,
    KwContinue,
    KwDefault,
    KwDo,
    KwDouble,
    KwElse,
    KwEnum,
    KwExtern,
    KwFloat,
    KwFor,
    KwGoto,
    KwIf,
    KwInt,
    KwLong,
    KwRegister,
    KwRestrict,
    KwReturn,
    KwShort,
    KwSigned,
    KwSizeof,
    KwStatic,
    KwStruct,
    KwSwitch,
    KwTypedef,
    KwUnion,
    KwUnsigned,
    KwVoid,
    KwVolatile,
    KwWhile,

    //operators 
    Plus,
    Minus,
    Star,
    Slash,
    Percent,

    Equal,
    EqualEqual,
    NotEqual,

    Less,
    LessEqual,
    Greater,
    GreaterEqual,

    LogicalAnd,
    LogicalNot,
    LogicalOr,

    BitwiseAnd,
    BitwiseOr,
    BitwiseXor,
    BitwiseNot,

    PlusPlus,
    MinusMinus,

    LeftShift,
    RightShift,

    Arrow,

    //Assignment Operator
    PlusEqual,
    MinusEqual,
    StarEqual,
    SlashEqual,
    PercentEqual,

    AndEqual,
    OrEqual,
    XorEqual,
    LeftShiftEqual,
    RightShiftEqual,

    //Punctuation
    LeftParen,
    RightParen,

    LeftBrace,
    RightBrace,

    LeftBracket,
    RightBracket,

    Comma,
    Semicolon,
    Colon,
    Question,

    Dot,
};

struct SourceLocation{
    std::size_t offset = 0;
    std::size_t line = 1;
    std::size_t column = 1;
};

struct Token{
    TokenType type = TokenType::Invalid;
    std::string lexeme;
    SourceLocation location;
};

const char* tokenTypeName(TokenType type);
