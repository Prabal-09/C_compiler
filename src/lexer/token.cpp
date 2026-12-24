#include "lexer/token.hpp"

const char* tokenTypeName(TokenType type){
    switch (type){
        // Special
        case TokenType::EndOfFile:
            return "EOF";
        case TokenType::Invalid:
            return "Invalid";

        // Identifiers and Literals
        case TokenType::Identifier:
            return "Identifier";
        case TokenType::IntegerLiteral:
            return "IntegerLiteral";
        case TokenType::FloatingLiteral:
            return "FloatingLiteral";
        case TokenType::CharacterLiteral:
            return "CharacterLiteral";
        case TokenType::StringLiteral:
            return "StringLiteral";

        // Keywords
        case TokenType::KwAuto:
            return "KwAuto";
        case TokenType::KwBreak:
            return "KwBreak";
        case TokenType::KwCase:
            return "KwCase";
        case TokenType::KwChar:
            return "KwChar";
        case TokenType::KwConst:
            return "KwConst";
        case TokenType::KwContinue:
            return "KwContinue";
        case TokenType::KwDefault:
            return "KwDefault";
        case TokenType::KwDo:
            return "KwDo";
        case TokenType::KwDouble:
            return "KwDouble";
        case TokenType::KwElse:
            return "KwElse";
        case TokenType::KwEnum:
            return "KwEnum";
        case TokenType::KwExtern:
            return "KwExtern";
        case TokenType::KwFloat:
            return "KwFloat";
        case TokenType::KwFor:
            return "KwFor";
        case TokenType::KwGoto:
            return "KwGoto";
        case TokenType::KwIf:
            return "KwIf";
        case TokenType::KwInt:
            return "KwInt";
        case TokenType::KwLong:
            return "KwLong";
        case TokenType::KwRegister:
            return "KwRegister";
        case TokenType::KwRestrict:
            return "KwRestrict";
        case TokenType::KwReturn:
            return "KwReturn";
        case TokenType::KwShort:
            return "KwShort";
        case TokenType::KwSigned:
            return "KwSigned";
        case TokenType::KwSizeof:
            return "KwSizeof";
        case TokenType::KwStatic:
            return "KwStatic";
        case TokenType::KwStruct:
            return "KwStruct";
        case TokenType::KwSwitch:
            return "KwSwitch";
        case TokenType::KwTypedef:
            return "KwTypedef";
        case TokenType::KwUnion:
            return "KwUnion";
        case TokenType::KwUnsigned:
            return "KwUnsigned";
        case TokenType::KwVoid:
            return "KwVoid";
        case TokenType::KwVolatile:
            return "KwVolatile";
        case TokenType::KwWhile:
            return "KwWhile";

        // Operators
        case TokenType::Plus:
            return "Plus";
        case TokenType::Minus:
            return "Minus";
        case TokenType::Star:
            return "Star";
        case TokenType::Slash:
            return "Slash";
        case TokenType::Percent:
            return "Percent";

        case TokenType::Equal:
            return "Equal";
        case TokenType::EqualEqual:
            return "EqualEqual";
        case TokenType::NotEqual:
            return "NotEqual";

        case TokenType::Less:
            return "Less";
        case TokenType::LessEqual:
            return "LessEqual";
        case TokenType::Greater:
            return "Greater";
        case TokenType::GreaterEqual:
            return "GreaterEqual";

        case TokenType::LogicalAnd:
            return "LogicalAnd";
        case TokenType::LogicalNot:
            return "LogicalNot";
        case TokenType::LogicalOr:
            return "LogicalOr";

        case TokenType::BitwiseAnd:
            return "BitwiseAnd";
        case TokenType::BitwiseOr:
            return "BitwiseOr";
        case TokenType::BitwiseXor:
            return "BitwiseXor";
        case TokenType::BitwiseNot:
            return "BitwiseNot";

        case TokenType::PlusPlus:
            return "PlusPlus";
        case TokenType::MinusMinus:
            return "MinusMinus";

        case TokenType::LeftShift:
            return "LeftShift";
        case TokenType::RightShift:
            return "RightShift";

        case TokenType::Arrow:
            return "Arrow";

        // Assignment Operators
        case TokenType::PlusEqual:
            return "PlusEqual";
        case TokenType::MinusEqual:
            return "MinusEqual";
        case TokenType::StarEqual:
            return "StarEqual";
        case TokenType::SlashEqual:
            return "SlashEqual";
        case TokenType::PercentEqual:
            return "PercentEqual";

        case TokenType::AndEqual:
            return "AndEqual";
        case TokenType::OrEqual:
            return "OrEqual";
        case TokenType::XorEqual:
            return "XorEqual";
        case TokenType::LeftShiftEqual:
            return "LeftShiftEqual";
        case TokenType::RightShiftEqual:
            return "RightShiftEqual";

        // Punctuation
        case TokenType::LeftParen:
            return "LeftParen";
        case TokenType::RightParen:
            return "RightParen";
        case TokenType::LeftBrace:
            return "LeftBrace";
        case TokenType::RightBrace:
            return "RightBrace";
        case TokenType::LeftBracket:
            return "LeftBracket";
        case TokenType::RightBracket:
            return "RightBracket";
        case TokenType::Comma:
            return "Comma";
        case TokenType::Semicolon:
            return "Semicolon";
        case TokenType::Colon:
            return "Colon";
        case TokenType::Question:
            return "Question";
        case TokenType::Dot:
            return "Dot";
    }

    return "Unknown";
}
