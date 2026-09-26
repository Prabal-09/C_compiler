#include "lexer/token.hpp"

const char* tokenTypeName(TokenType type){
    switch (type){
        case TokenType::EndOfFile:
            return "EOF";

        case TokenType::Invalid:
            return "Invalid";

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

        case TokenType::KwInt:
            return "KwInt";
        
        case TokenType::KwReturn:
            return "KwReturn";

        case TokenType::KwIf:
            return "KwIf";

        case TokenType::KwElse:
            return "KwElse";
        
        case TokenType::KwWhile:
            return "KwWhile";
        
        case TokenType::KwFor:
            return "KwFor";

        case TokenType::Plus:
            return "Plus";

        case TokenType::Minus:
            return "Minus";

        case TokenType::Star:
            return "Star";

        case TokenType::Slash:
            return "Slash";

        case TokenType::Equal:
            return "Equal";
        
        case TokenType::EqualEqual:
            return "EqualEqual";

        case TokenType::Semicolon:
            return "Semicolon";

        case TokenType::LeftParen:
            return "LeftParen";

        case TokenType::RightParen:
            return "RightParen";

        case TokenType::LeftBrace:
            return "LeftBrace";

        case TokenType::RightBrace:
            return "RightBrace";

        default:
            return "Unknown";
    }
}