//
// Created by VIK on 7/4/2026.
//

#include "../include/calculator.hpp"
#include <cmath>
#include <iostream>
#include <set>
#include <vector>
#include <stack>

inline std::string str_val(Token t) {
    return std::get<std::string>(t.value);
}

inline rational rational_val(Token t) {
    return std::get<rational>(t.value);
}

uint8_t calculator::get_precedence(const Token& c) {
    if (c.type == TokenType::UnaryOperator) return 4;
    if (c.type != TokenType::Operator) return 0;
    std::string op = str_val(c);
    if (op == "^")
        return 3;
    if (op == "/" || op == "*" || op == "%")
        return 2;
    if (op == "+" || op == "-")
        return 1;
    return 0;
}

bool esteCifraBaza(char c, int baza) {
    if (baza == 2)  return c == '0' || c == '1';
    if (baza == 8)  return c >= '0' && c <= '7';
    if (baza == 16) return std::isdigit(static_cast<unsigned char>(c)) ||
                           (std::tolower(static_cast<unsigned char>(c)) >= 'a' &&
                            std::tolower(static_cast<unsigned char>(c)) <= 'f');
    if (baza == 10) return std::isdigit(static_cast<unsigned char>(c));
    return false;
}

std::vector<Token> tokenize(const std::string& s) {
    static const std::set<unsigned char> operators = {'+', '-', '*', '/', '^', '%'};
    std::vector<Token> result;
    auto inmultireImplicita = [&result](TokenType curent) -> bool {
        if (result.empty()) return true;
        TokenType ultim = result.back().type;
        bool ultimNumar = ultim == TokenType::Number;
        bool curentNumar = curent == TokenType::Number;
        if (ultimNumar && curentNumar) return false;
        if (ultimNumar || ultim == TokenType::RPAR) result.emplace_back(TokenType::Operator, "*");
        return true;
    };
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == ' ') continue;

        if (operators.contains(static_cast<unsigned char>(s[i]))) {
            bool poateFiUnar = (s[i] == '+' || s[i] == '-') &&
                (result.empty() ||
                 result.back().type == TokenType::Operator ||
                 result.back().type == TokenType::UnaryOperator ||
                 result.back().type == TokenType::LPAR);
            if (poateFiUnar)
                result.emplace_back(TokenType::UnaryOperator, std::string(1, s[i]));
            else
                result.emplace_back(TokenType::Operator, std::string(1, s[i]));
        }
        else if (s[i] == '(') {
            inmultireImplicita(TokenType::LPAR);
            result.emplace_back(TokenType::LPAR, "(");
        }
        else if (s[i] == ')') {
            result.emplace_back(TokenType::RPAR, ")");
        }
        else if (std::isdigit(static_cast<unsigned char>(s[i])) || s[i] == '.') {
            if (!inmultireImplicita(TokenType::Number)) {
                std::cerr << "Operator lipsa intre doua valori\n";
                result.emplace_back(TokenType::Invalid, std::string(1, s[i]));
                return result;
            }
            int baza = 10;
            size_t j = i;
            std::string prec = "0";
            if (s[i] == '0' && i + 1 < s.size() &&
               (std::tolower(static_cast<unsigned char>(s[i + 1])) == 'x' ||
                std::tolower(static_cast<unsigned char>(s[i + 1])) == 'o' ||
                std::tolower(static_cast<unsigned char>(s[i + 1])) == 'b')) {
                unsigned char prefix = std::tolower(static_cast<unsigned char>(s[i + 1]));
                baza = (prefix == 'x') ? 16 : (prefix == 'o') ? 8 : 2;
                j = i + 2;
                prec.push_back(static_cast<char>(prefix));
                }
            std::string nr;
            bool digitFound = false;
            while (j < s.size() && esteCifraBaza(s[j], baza)) {
                digitFound = true;
                nr.push_back(s[j]);
                ++j;
            }
            if (j < s.size() && s[j] == '.') {
                nr.push_back(s[j]);
                ++j;
                while (j < s.size() && (esteCifraBaza(s[j], baza) || s[j] == '.')) {
                    if (s[j] == '.') {
                        std::cerr << "Numarul are deja prea multe puncte\n";
                        result.emplace_back(TokenType::Invalid, nr + '.');
                        return result;
                    }
                    digitFound = true;
                    nr.push_back(s[j]);
                    ++j;
                }
            }
            i = j - 1;
            if (!digitFound) {
                std::cerr << "Numarul nu are cifre\n";
                result.emplace_back(TokenType::Invalid, nr);
                return result;
            }
            result.emplace_back(rational{prec.append(nr)});
        }
        else {
            std::cerr << "Caracter necunoscut\n";
            result.emplace_back(TokenType::Invalid, std::string(1, s[i]));
            return result;
        }
    }
    return result;
}

std::vector<Token> calculator::infix_to_postfix(const std::vector<Token>& infix) {
    std::vector<Token> result;
    std::stack<Token> st;
    for (const Token& ch : infix) {
        if (ch.type == TokenType::Number) {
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

Token calculator::aplicaUnar(const Token& a, const std::string& op) {
    rational val_a{rational_val(a)};
    if (op == "+") return Token{val_a};
    if (op == "-") return Token{-val_a};
    return Token{TokenType::Invalid, op};
}

Token calculator::aplica(const Token& a, const Token& b, const std::string& op) {
    rational val_a{rational_val(a)}, val_b{rational_val(b)};
    if (op == "+") return Token{val_a + val_b};
    if (op == "-") return Token{val_a - val_b};
    if (op == "*") return Token{val_a * val_b};
    if (op == "/") {
        if (val_b == rational{0}) {
            std::cerr << "Impartire la zero\n";
            return Token{TokenType::Invalid, op};
        }
        return Token{val_a / val_b};
    }
    if (op == "%") {
        if (!val_a.is_int() || !val_b.is_int()) std::cerr << "Nu se poate aplica operatorul % pe float-uri\n";
        else if (val_b == rational{0}) std::cerr << "Modulo la zero\n";
        else return Token{val_a % val_b};
    }
    if (op == "^") return rational::pow(val_a, val_b);
    return Token{TokenType::Invalid, op};
}

rational calculator::evaluate(const std::vector<Token>& infix) {
    for (const Token& t : infix) {
        if (t.type == TokenType::Invalid) {
            std::cerr << "Expresie invalida\n";
            return rational{};
        }
    }
    std::vector<Token> postfix = infix_to_postfix(infix);
    std::stack<Token> st;
    for (const Token& t : postfix) {
        if (t.type == TokenType::Number) {
            st.push(t);
        }
        else if (t.type == TokenType::UnaryOperator) {
            if (st.empty()) {
                std::cerr << "Expresie invalida\n";
                return rational{};
            }
            Token a = st.top(); st.pop();
            Token rezultat = aplicaUnar(a, str_val(t));
            if (rezultat.type == TokenType::Invalid) {
                std::cerr << "Operatie invalida\n";
                return rational{};
            }
            st.push(rezultat);
        }
        else if (t.type == TokenType::Operator) {
            if (st.size() < 2) {
                std::cerr << "Expresie invalida\n";
                return std::nan("");
            }
            Token b = st.top(); st.pop();
            Token a = st.top(); st.pop();
            Token rezultat = aplica(a, b, str_val(t));
            if (rezultat.type == TokenType::Invalid) {
                std::cerr << "Operatie invalida\n";
                return std::nan("");
            }
            st.push(rezultat);
        }
    }
    if (st.size() != 1) {
        std::cerr << "Expresie invalida\n";
        return std::nan("");
    }
    return rational_val(st.top());
}

