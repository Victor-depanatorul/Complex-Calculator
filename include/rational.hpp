//
// Created by VIK on 7/3/2026.
//

#ifndef POLINOAME_RATIONAL_H
#define POLINOAME_RATIONAL_H

#include <iosfwd>
#include <optional>
#include <type_traits>
#include <utility>
#include "BigInt.hpp"

class rational {
    BigInt numarator = 0, numitor = 1;
    static BigInt gcd (BigInt a, BigInt b);
    static void simplifica(BigInt& a, BigInt& b);

public:
    rational() = default;

    rational(BigInt numarator) : numarator(std::move(numarator)) {}
    rational(BigInt numerator, BigInt denominator) : numarator(std::move(numerator)), numitor(std::move(denominator)) {
        simplifica(numarator, numitor);
        if (numitor < 0) {numarator = -numarator; numitor = -numitor; }

    }

    rational(const std::string& big_fp);
    
    template<typename T> requires std::is_integral_v<T>
    rational(T numarator) : numarator(static_cast<BigInt>(numarator)) {}

    template<typename T> requires std::is_integral_v<T>
    rational(T a_, T b_) {
        auto a = static_cast<BigInt>(a_), b = static_cast<BigInt>(b_);
        simplifica(a, b);
        if (b < 0) { a = -a; b = -b; }
        numarator = a; numitor = b;
    }

    template<typename T> requires std::is_floating_point_v<T>
    rational(T a) {
        *this = rational{std::to_string(a)};
    }

    template<typename T> requires std::is_floating_point_v<T>
    rational(T a, T b) {
        *this = rational{std::to_string(a), std::to_string(b)};
    }

    template <typename T> requires std::is_floating_point_v<T>
    explicit operator T() const {return numarator/numitor;}
    [[nodiscard]] rational invers() const;

    template <typename T> requires(std::is_arithmetic_v<T>)
    explicit operator T() const {
        return static_cast<T>(numarator)/static_cast<T>(numitor);
    }

    explicit operator BigInt() const {
        if (is_int()) return BigInt{numarator};
        return BigInt{numarator / numitor};
    }

    static rational abs(const rational& a) {rational res = (a < rational{}) ? -a : a; return res;}
    // rezultat exact sau nullopt (0 la putere nepozitiva, radacina para din negativ, rezultat irational)
    static std::optional<rational> pow(const rational& a, const rational& b);

    friend std::optional<rational> try_exact_divide(const rational& a, const rational& b) {
        if (b == rational{}) return std::nullopt;
        return a / b;
    }
    [[nodiscard]] bool is_int() const {return numitor == 1;}
    friend rational operator+(const rational& a, const rational& b);
    friend rational operator-(const rational& a);
    friend rational operator-(const rational& a, const rational& b);
    friend rational operator*(const rational& a, const rational& b);
    friend rational operator/(const rational& a, const rational& b);
    friend rational operator%(const rational& a, const rational& b);
    rational& operator+=(const rational& a);
    rational& operator-=(const rational& a);
    rational& operator*=(const rational& b);
    rational& operator/=(const rational& b);
    rational operator++();
    rational operator--();
    rational operator++(int);
    rational operator--(int);
    friend bool operator==(const rational& a, const rational& b);
    friend bool operator!=(const rational& a, const rational& b);
    friend bool operator<(const rational& a, const rational& b);
    friend bool operator>(const rational& a, const rational& b);
    friend bool operator>=(const rational& a, const rational& b);
    friend bool operator<=(const rational& a, const rational& b);
    friend std::ostream& operator<<(std::ostream& os, const rational& r);
    friend std::istream& operator>>(std::istream& is, rational& r);
};


#endif //POLINOAME_RATIONAL_H