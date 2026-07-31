//
// Created by VIK on 7/4/2026.
//

#ifndef POLINOAME_CALCULATOR_HPP
#define POLINOAME_CALCULATOR_HPP
#include <string>
#include <vector>
#include <cstdint>
#include <iostream>
#include <unordered_set>
#include <variant>

#include "rational.hpp"

enum class TokenType {
    Number,
    Operator,
    UnaryOperator,
    LPAR,
    RPAR,
    Invalid
};

struct Token {
    TokenType type;
    std::variant<rational, std::string> value;
    Token(TokenType type, std::string value) : type(type), value(std::move(value)) {
        if (type == TokenType::Number) {std::cerr << "Token type is not Number!\n"; this->value = "";}
    }
    Token(const rational& value) : type(TokenType::Number), value(value) {}
};

class calculator {
    static const std::unordered_set<char> operators;

    static std::vector<Token> infix_to_postfix(const std::vector<Token>& infix);
    static uint8_t get_precedence(const Token& c);
    static bool isRightAssociative(const Token& c) {
        if (c.type == TokenType::UnaryOperator) return true;
        return c.type == TokenType::Operator && std::get<std::string>(c.value) == "^";
    }
    calculator() = default;
    static Token aplicaUnar(const Token& a, const std::string& op);
    static Token aplica(const Token& a, const Token& b, const std::string& op);

    public:

    static calculator& get_calculator() {
        static calculator calculator;
        return calculator;
    }

    static rational evaluate(const std::vector<Token>& infix);
};



#endif //POLINOAME_CALCULATOR_HPP