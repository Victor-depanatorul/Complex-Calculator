//
// Created by VIK on 7/4/2026.
//

#ifndef POLINOAME_CALCULATOR_HPP
#define POLINOAME_CALCULATOR_HPP
#include <string>
#include <vector>
#include <cstdint>
#include <unordered_set>

enum class TokenType {
    Int,
    Float,
    Operator,
    LPAR,
    RPAR
};

struct Token {
    TokenType type;
    std::string value;
    Token(TokenType type, std::string value) : type(type), value(std::move(value)) {}
};

class calculator {
    static const std::unordered_set<char> operators;

    static std::vector<Token> infix_to_postfix(const std::vector<Token>& infix);
    static uint8_t get_precedence(const Token& c);
    static bool isRightAssociative(const Token& c) {
        return c.type == TokenType::Operator && c.value == "^";
    }
    calculator() = default;
    static double aplica(double a, double b, const std::string& op);
    public:

    static calculator& get_calculator() {
        static calculator calculator;
        return calculator;
    }

    static double evaluate(const std::vector<Token>& infix);
};



#endif //POLINOAME_CALCULATOR_HPP