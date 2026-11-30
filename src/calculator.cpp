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

inline complex<rational> complex_val(Token t) {
    return std::get<complex<rational>>(t.value);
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
                char prefix = static_cast<char>(std::tolower(static_cast<unsigned char>(s[i + 1])));
                baza = (prefix == 'x') ? 16 : (prefix == 'o') ? 8 : 2;
                j = i + 2;
                prec.push_back(prefix);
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
                        result.emplace_back(TokenType::Invalid, nr);
                        return result;
                    }
                    digitFound = true;
                    nr.push_back(s[j]);
                    ++j;
                }
            }
            bool is_complex = (j < s.size() && s[j] == 'i');
            j += is_complex;
            i = j - 1;
            if (!digitFound) {
                std::cerr << "Numarul nu are cifre\n";
                result.emplace_back(TokenType::Invalid, nr);
                return result;
            }
            rational res = rational{prec.append(nr)};
            if (is_complex) result.emplace_back(complex<rational>{rational{}, res});
            else result.emplace_back(complex<rational>{res});

        }
        else if (s[i] == 'i') result.emplace_back(complex<rational>{rational{}, rational{1}});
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
    complex<rational> val_a{complex_val(a)};
    if (op == "+") return Token{val_a};
    if (op == "-") return Token{-val_a};
    return Token{TokenType::Invalid, op};
}

Token calculator::aplica(const Token& a, const Token& b, const std::string& op) {
    complex<rational> val_a{complex_val(a)}, val_b{complex_val(b)};
    if (op == "+") return Token{val_a + val_b};
    if (op == "-") return Token{val_a - val_b};
    if (op == "*") return Token{val_a * val_b};
    if ((op == "/" || op == "%") && val_b == complex<rational>{}) {
        std::cerr << "Impartire la zero\n";
        return Token{TokenType::Invalid, op};
    }
    if (op == "/") return Token{val_a / val_b};
    if (op == "%") {
        if (!val_a.real().is_int() || !val_a.imag().is_int() || !val_b.real().is_int() || !val_b.imag().is_int()) {
            std::cerr << "Operatorul % cere numere intregi sau intregi Gaussieni\n";
            return Token{TokenType::Invalid, op};
        }
        return Token{val_a % val_b};
    }
    if (op == "^") {
        if (val_b.imag() != rational{}) {
            std::cerr << "Exponentii complecsi nu sunt inca implementati\n";
            return Token{TokenType::Invalid, op};
        }
        const rational& e = val_b.real();
        if (val_a.imag() == rational{}) {
            auto rez = rational::pow(val_a.real(), e);
            if (!rez) return Token{TokenType::Invalid, op};
            return Token{complex<rational>{*rez}};
        }
        if (!e.is_int()) {
            std::cerr << "Radacinile numerelor complexe nu sunt inca implementate\n";
            return Token{TokenType::Invalid, op};
        }
        // ridicare la putere prin ridicari repetate la patrat; baza e nenula, deci inversul exista
        complex<rational> rez{rational{1}}, baza = val_a;
        for (BigInt n = BigInt::abs(static_cast<BigInt>(e)); !n.zero(); n >>= 1) {
            if (n % 2 != 0) rez *= baza;
            baza *= baza;
        }
        return Token{e < rational{} ? complex<rational>{rational{1}} / rez : rez};
    }
    return Token{TokenType::Invalid, op};
}

complex<rational> calculator::evaluate(const std::vector<Token> &infix) {
    for (const Token& t : infix) {
        if (t.type == TokenType::Invalid) {
            std::cerr << "Expresie invalida\n";
            return complex<rational>{};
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
                return complex<rational>{};
            }
            Token a = st.top(); st.pop();
            Token rezultat = aplicaUnar(a, str_val(t));
            if (rezultat.type == TokenType::Invalid) {
                std::cerr << "Operatie invalida\n";
                return complex<rational>{};
            }
            st.push(rezultat);
        }
        else if (t.type == TokenType::Operator) {
            if (st.size() < 2) {
                std::cerr << "Expresie invalida\n";
                return complex<rational>{};
            }
            Token b = st.top(); st.pop();
            Token a = st.top(); st.pop();
            Token rezultat = aplica(a, b, str_val(t));
            if (rezultat.type == TokenType::Invalid) {
                std::cerr << "Operatie invalida\n";
                return complex<rational>{};
            }
            st.push(rezultat);
        }
    }
    if (st.size() != 1) {
        std::cerr << "Expresie invalida\n";
        return complex<rational>{};
    }
    return complex_val(st.top());
}

