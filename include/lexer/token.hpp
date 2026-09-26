#pragma once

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
    Percentage,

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
    BitwiseOr,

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

    comma,
    Semicolon,
    colon,
    Question,

    Dot,
};

struct SourceLocation{
    std::size_t offset;
    std::size_t line;
    std::size_t column;
};

struct Token{
    TokenType type;
    std::string lexeme;
    SourceLocation location;
};

const char* tokenTypeName(TokenType type);