//
// Created by VIK on 7/21/2026.
//

#ifndef BIGINTS_BIGINT_HPP
#define BIGINTS_BIGINT_HPP
#include <cstdint>
#include <iostream>
#include <vector>
#include <string>
#include <type_traits>


class BigInt {
    std::vector<uint32_t> digit;
    int8_t sign = 1;
    static constexpr uint32_t base_power = 32;
    static constexpr uint32_t MOD = 0xFFFFFFFF;
    static constexpr uint64_t base = 0x100000000;
    static constexpr size_t karatsuba_threshold = 4;


    void normalize() {
        while (!digit.empty() && digit.back() == 0) digit.pop_back();
        if (zero()) sign = 1;
    }

    static void shiftLimbs(BigInt& x, size_t k);
    static int compareMag(const BigInt& lhs, const BigInt& rhs);
    static BigInt schoolbook(const BigInt& lhs, const BigInt& rhs);
    static BigInt Multiply(const BigInt& lhs, const BigInt& rhs);
    static BigInt shiftBitsLeft(const BigInt& lhs, uint32_t shift);
    static BigInt shiftBitsRight(const BigInt& lhs, uint32_t shift);
    static uint64_t toShiftCount(const BigInt& x);
    static std::pair<BigInt, BigInt> divmod(const BigInt& lhs, const BigInt& rhs);
    static uint32_t charVal(char c);
    void mulAddSmall(uint32_t mul, uint32_t add);
    void parseDecimal(const std::string& s, size_t start);
    void parsePow2(const std::string& s, size_t start, uint32_t b);
    [[nodiscard]] std::string toDecimal() const;
    static void shortDiv(const BigInt& u, uint32_t v, BigInt& q, uint32_t& r);

public:

    [[nodiscard]] bool zero() const {return digit.empty();}

    BigInt() = default;

    template <typename T> requires std::is_arithmetic_v<T>
    BigInt(T val) {
        uint64_t aux = val;
        if (val < 0) {
            sign = -1;
            if (val == INT64_MIN) {
                digit = std::vector<uint32_t>{0, 0, 1};
                return;
            }

            aux = -val;
        }

        while (aux > 0) {
            uint64_t res = aux & MOD;
            digit.push_back(static_cast<uint32_t>(res));
            aux >>= base_power;
        }
    }
    BigInt(const std::string& num);

    static BigInt abs(const BigInt& x) {BigInt res = x; res.sign = static_cast<int8_t>(-res.sign) ;return res;}
    static BigInt pow(const BigInt& x, const BigInt& y);

    friend BigInt operator+(const BigInt& lhs, const BigInt& rhs);
    BigInt operator-() const{
        BigInt aux{*this};
        aux.sign = static_cast<int8_t>(-sign);
        return aux;
    }


    friend BigInt operator-(const BigInt& lhs, const BigInt& rhs);
    friend BigInt operator*(const BigInt& lhs, const BigInt& rhs);
    friend BigInt operator/(const BigInt& lhs, const BigInt& rhs);
    friend BigInt operator%(const BigInt& lhs, const BigInt& rhs);
    friend std::ostream& operator<<(std::ostream& os, const BigInt& x);
    friend std::istream& operator>>(std::istream& is, BigInt& x);
    friend BigInt operator<<(const BigInt& lhs, const BigInt& rhs);
    friend BigInt operator>>(const BigInt& lhs, const BigInt& rhs);
    BigInt operator+=(const BigInt& rhs) {return *this = *this + rhs; }
    BigInt operator-=(const BigInt& rhs) {return *this = *this - rhs; }
    BigInt operator*=(const BigInt& rhs) {return *this = *this * rhs; }
    BigInt operator/=(const BigInt& rhs) {return *this = *this / rhs; }
    BigInt operator%=(const BigInt& rhs) {return *this = *this % rhs; }
    BigInt operator<<=(const BigInt& rhs) {return *this = *this << rhs; }
    BigInt operator>>=(const BigInt& rhs) {return *this = *this >> rhs; }
    BigInt operator++() {
        *this += 1;
        return *this;
    }
    BigInt operator++(int) {
        BigInt res{*this};
        *this += 1;
        return res;
    }
    BigInt operator--() {
        *this -= 1;
        return *this;
    }
    BigInt operator--(int) {
        BigInt res{*this};
        *this -= 1;
        return res;
    }
    bool operator<=(const BigInt& rhs) const {
        if (sign != rhs.sign) return sign < rhs.sign;
        if (sign == -1) return compareMag(*this, rhs) >= 0;
        return compareMag(*this, rhs) <= 0;
    }
    bool operator>(const BigInt& rhs) const {return !(*this <= rhs);}
    bool operator==(const BigInt& rhs) const {return *this <= rhs && rhs <= *this;}
    bool operator!=(const BigInt& rhs) const {return !(*this == rhs);}
    bool operator>=(const BigInt& rhs) const {return rhs <= *this;}
    bool operator<(const BigInt& rhs) const {return *this <= rhs && *this != rhs;}
};


#endif //BIGINTS_BIGINT_HPP