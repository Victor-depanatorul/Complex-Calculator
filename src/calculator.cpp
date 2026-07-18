//
// Created by VIK on 7/4/2026.
//

#include "../include/calculator.hpp"
#include <cmath>
#include <iostream>
#include <vector>
#include <stack>


uint8_t calculator::get_precedence(const Token& c) {
    if (c.type != TokenType::Operator) return 0;
    if (c.value == "^")
        return 3;
    if (c.value == "/" || c.value == "*")
        return 2;
    if (c.value == "+" || c.value == "-")
        return 1;
    return 0;
}

bool esteCifraBaza(char c, int baza) {
    if (baza == 2)  return c == '0' || c == '1';
    if (baza == 8)  return c >= '0' && c <= '7';
    if (baza == 16) return std::isdigit(static_cast<unsigned char>(c)) ||
                           (std::tolower(static_cast<unsigned char>(c)) >= 'a' &&
                            std::tolower(static_cast<unsigned char>(c)) <= 'f');
    return false;
}

std::vector<Token> tokenize(const std::string& s) {
    std::vector<Token> result;
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == ' ') continue;

        if (s[i] == '+' || s[i] == '-' || s[i] == '*' || s[i] == '/' || s[i] == '^') {
            result.emplace_back(TokenType::Operator, std::string(1, s[i]));
        }
        else if (s[i] == '(') {
            result.emplace_back(TokenType::LPAR, "(");
        }
        else if (s[i] == ')') {
            result.emplace_back(TokenType::RPAR, ")");
        }
        else if (s[i] == '0' && i + 1 < s.size() &&
                 (s[i + 1] == 'x' || s[i + 1] == 'o' || s[i + 1] == 'b')) {
            char prefix = s[i + 1];
            int baza = (prefix == 'x') ? 16 : (prefix == 'o') ? 8 : 2;
            size_t j = i + 2;
            std::string cifre;
            while (j < s.size() && esteCifraBaza(s[j], baza)) {
                cifre.push_back(s[j]);
                ++j;
            }
            if (cifre.empty()) {
                throw std::runtime_error(std::string("Numar fara cifre dupa prefix: 0") + prefix);
            }
            long long valoare = std::stoll(cifre, nullptr, baza);
            result.emplace_back(TokenType::Int, std::to_string(valoare));
            i = j - 1;
        }
        else if (std::isdigit(static_cast<unsigned char>(s[i])) || s[i] == '.') {
            std::string number;
            bool punct = false;
            size_t j = i;
            while (j < s.size() &&
                   (std::isdigit(static_cast<unsigned char>(s[j])) || s[j] == '.')) {
                if (s[j] == '.') {
                    if (punct) throw std::runtime_error("Numar cu prea multe puncte");
                    punct = true;
                }
                number.push_back(s[j]);
                ++j;
            }
            if (number == ".") throw std::runtime_error("Punct zecimal fara cifre");
            result.emplace_back(punct ? TokenType::Float : TokenType::Int, number);
            i = j - 1;
        }
        else {
            throw std::runtime_error(std::string("Caracter necunoscut: ") + s[i]);
        }
    }
    return result;
}

std::vector<Token> calculator::infix_to_postfix(const std::vector<Token>& infix) {
    std::vector<Token> result;
    std::stack<Token> st;
    for (const Token& ch : infix) {
        if (ch.type == TokenType::Int || ch.type == TokenType::Float) {
            result.push_back(ch);
        } else if (ch.type == TokenType::LPAR) {
            st.push(ch);
        } else if (ch.type == TokenType::RPAR) {
            while (!st.empty() && st.top().type != TokenType::LPAR) {
                result.push_back(st.top());
                st.pop();
            }
            if (!st.empty()) st.pop();
        } else {
            while (!st.empty() && st.top().type != TokenType::LPAR &&
                   (get_precedence(st.top()) > get_precedence(ch) ||
                    (get_precedence(st.top()) == get_precedence(ch) && !isRightAssociative(ch)))) {
                result.push_back(st.top());
                st.pop();
                    }
            st.push(ch);
        }
    }
    while (!st.empty()) {
        result.push_back(st.top());
        st.pop();
    }
    return result;
}

double calculator::aplica(double a, double b, const std::string& op) {
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "*") return a * b;
    if (op == "/") {
        if (b == 0.0) throw std::runtime_error("Impartire la zero");
        return a / b;
    }
    if (op == "^") return std::pow(a, b);
    throw std::runtime_error("Operator necunoscut: " + op);
}

double calculator::evaluate(const std::vector<Token>& infix) {
    std::vector<Token> postfix = infix_to_postfix(infix);
    std::stack<double> st;
    for (const Token& t : postfix) {
        if (t.type == TokenType::Int || t.type == TokenType::Float) {
            st.push(std::stod(t.value));
        } else if (t.type == TokenType::Operator) {
            if (st.size() < 2) throw std::runtime_error("Expresie invalida");
            double b = st.top(); st.pop();
            double a = st.top(); st.pop();
            st.push(aplica(a, b, t.value));
        }
    }
    if (st.size() != 1) throw std::runtime_error("Expresie invalida");
    return st.top();
}

