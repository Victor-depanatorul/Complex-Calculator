//
// Created by VIK on 7/21/2026.
//

#include "../include/BigInt.hpp"
#include <algorithm>
#include <cstring>
#include <iostream>

BigInt::BigInt(const std::string& num) {
    size_t i = 0;
    if (i < num.size() && (num[i] == '-' || num[i] == '+')) {
        if (num[i] == '-') sign = -1;
        ++i;
    }
    uint32_t b = 10;
    if (i + 1 < num.size() && num[i] == '0') {
        char c = num[i + 1];
        if (c == 'b' || c == 'B') { b = 2; i += 2; }
        else if (c == 'o' || c == 'O') { b = 8; i += 2; }
        else if (c == 'x' || c == 'X') { b = 16; i += 2; }
    }
    if (b == 10) parseDecimal(num, i);
    else parsePow2(num, i, b);
    normalize();
}

void BigInt::shiftLimbs(BigInt& x, size_t k) {
    if (x.zero()) return;
    x.digit.insert(x.digit.begin(), k, 0);
}

int BigInt::compareMag(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.digit.size() != rhs.digit.size())
        return lhs.digit.size() < rhs.digit.size() ? -1 : 1;
    for (size_t i = lhs.digit.size(); i-- > 0; ) {
        if (lhs.digit[i] != rhs.digit[i])
            return lhs.digit[i] < rhs.digit[i] ? -1 : 1;
    }
    return 0;
}

BigInt BigInt::schoolbook(const BigInt &lhs, const BigInt &rhs) {
    BigInt result;
    result.digit.resize(lhs.digit.size() + rhs.digit.size());
    for (size_t i = 0; i < lhs.digit.size(); ++i) {
        uint64_t carry = 0;
        for (size_t j = 0; j < rhs.digit.size(); ++j) {
            uint64_t cur = static_cast<uint64_t>(lhs.digit[i]) * rhs.digit[j]
                         + result.digit[i + j] + carry;
            result.digit[i + j] = static_cast<uint32_t>(cur & MOD);
            carry = cur >> base_power;
        }
        result.digit[i + rhs.digit.size()] += static_cast<uint32_t>(carry);
    }
    result.normalize();
    return result;
}

BigInt BigInt::Multiply(const BigInt &lhs, const BigInt &rhs) {
    if (lhs.zero() || rhs.zero()) return BigInt{0};
    size_t n = std::max(lhs.digit.size(), rhs.digit.size());
    if (n < karatsuba_threshold) return schoolbook(lhs, rhs);
    BigInt aux1 = lhs, aux2 = rhs;
    aux1.digit.resize(n);
    aux2.digit.resize(n);
    const auto m = static_cast<int64_t>(n >> 1);
    BigInt fh1, sh1, fh2, sh2;
    fh1.digit.assign(aux1.digit.begin(), aux1.digit.begin() + m);
    sh1.digit.assign(aux1.digit.begin() + m, aux1.digit.end());
    fh2.digit.assign(aux2.digit.begin(), aux2.digit.begin() + m);
    sh2.digit.assign(aux2.digit.begin() + m, aux2.digit.end());
    fh1.normalize();
    sh1.normalize();
    fh2.normalize();
    sh2.normalize();
    BigInt P1 = Multiply(sh1, sh2);
    BigInt P3 = Multiply(fh1, fh2);
    BigInt P2 = Multiply(fh1 + sh1, fh2 + sh2) - P1 - P3;
    shiftLimbs(P1, 2 * m);
    shiftLimbs(P2, m);
    return P1 + P2 + P3;
}

BigInt operator+(const BigInt& lhs, const BigInt& rhs) {
    if (lhs.sign == rhs.sign) {
        BigInt result;
        size_t n = std::max(lhs.digit.size(), rhs.digit.size());
        uint64_t carry = 0;
        for (size_t i = 0; i < n; ++i) {
            uint64_t a = i < lhs.digit.size() ? lhs.digit[i] : 0;
            uint64_t b = i < rhs.digit.size() ? rhs.digit[i] : 0;
            uint64_t s = a + b + carry;
            result.digit.push_back(static_cast<uint32_t>(s & BigInt::MOD));
            carry = s >> BigInt::base_power;
        }
        if (carry > 0) result.digit.push_back(static_cast<uint32_t>(carry));
        result.sign = lhs.sign;
        result.normalize();
        return result;
    }
    int cmp = BigInt::compareMag(lhs, rhs);
    if (cmp == 0) return BigInt{0};
    const BigInt& big = cmp > 0 ? lhs : rhs;
    const BigInt& small = cmp > 0 ? rhs : lhs;
    BigInt result;
    int64_t borrow = 0;
    for (size_t i = 0; i < big.digit.size(); ++i) {
        int64_t a = big.digit[i];
        int64_t b = i < small.digit.size() ? small.digit[i] : 0;
        int64_t d = a - b - borrow;
        if (d < 0) {
            d += static_cast<int64_t>(1) << BigInt::base_power;
            borrow = 1;
        }
        else borrow = 0;
        result.digit.push_back(static_cast<uint32_t>(d));
    }
    result.sign = big.sign;
    result.normalize();
    return result;
}

BigInt operator-(const BigInt& lhs, const BigInt& rhs) {
    return lhs+(-rhs);
}

BigInt operator*(const BigInt& lhs, const BigInt& rhs) {
    BigInt result = BigInt::Multiply(lhs, rhs);
    result.sign = static_cast<int8_t>(lhs.sign * rhs.sign);
    result.normalize();
    return result;
}

BigInt BigInt::shiftBitsLeft(const BigInt &lhs, uint32_t shift) {
    size_t n = lhs.digit.size();
    if (n == 0 || shift == 0) return lhs;
    BigInt result;
    result.digit.resize(n+1);
    uint32_t carry = 0;
    for (size_t i = 0; i < n; ++i) {
        uint64_t curr = (static_cast<uint64_t>(lhs.digit[i]) << shift) | carry;
        carry = curr >> 32;
        result.digit[i] = (static_cast<uint32_t>(curr));
    }
    if (carry > 0) result.digit[n] = carry;
    result.normalize();
    return result;
}


BigInt BigInt::shiftBitsRight(const BigInt &lhs, uint32_t shift) {
    size_t n = lhs.digit.size();
    if (n == 0 || shift == 0) return lhs;
    BigInt result;
    result.digit.resize(n);
    uint32_t carry = 0;
    for (size_t i = n; i-- > 0;) {
        uint32_t curr = (lhs.digit[i] >> shift) | carry;
        carry = lhs.digit[i] << (32 - shift) ;
        result.digit[i] = curr;
    }
    result.normalize();
    return result;
}

std::pair<BigInt, BigInt> BigInt::divmod(const BigInt &lhs, const BigInt &rhs) {
    auto make_bigint_pair = [](const BigInt& lhs, const BigInt& rhs) {return std::make_pair(lhs, rhs);};
    if (rhs.zero()) {std::cerr <<("BigInt: impartire la zero"); return make_bigint_pair(BigInt{}, BigInt{});}

    if (compareMag(lhs, rhs) < 0) {
        BigInt r = lhs;
        return {BigInt{}, r};
    }
    if (rhs.digit.size() == 1) {
        BigInt q; uint32_t r;
        shortDiv(lhs, rhs.digit[0], q, r);
        BigInt rem; if (r) rem.digit.push_back(r);
        q.sign = static_cast<int8_t>(lhs.sign * rhs.sign);
        rem.sign = lhs.sign;
        q.normalize(); rem.normalize();
        return {q, rem};
    }
    uint32_t s = 0;
    while (((rhs.digit.back() << s) & 0x80000000u) == 0) ++s;
    BigInt u = shiftBitsLeft(lhs, s); u.sign = 1;
    BigInt v = shiftBitsLeft(rhs, s); v.sign = 1;
    size_t n = v.digit.size();
    size_t m = u.digit.size() - n;
    u.digit.push_back(0);
    u.digit.push_back(0);

    BigInt quotient;
    quotient.digit.assign(m + 1, 0);

    for (size_t jj = 0; jj <= m; ++jj) {
        size_t j = m - jj;

        uint64_t top = (static_cast<uint64_t>(u.digit[j + n]) << base_power) | u.digit[j + n - 1];
        uint64_t qhat = top / v.digit[n - 1];
        uint64_t rhat = top % v.digit[n - 1];

        while (qhat >= base ||
               qhat * v.digit[n - 2] > (rhat << base_power) + u.digit[j + n - 2]) {
            --qhat;
            rhat += v.digit[n - 1];
            if (rhat >= base) break;
               }

        BigInt sub = v * BigInt{qhat};
        shiftLimbs(sub, j);

        BigInt uBig; uBig.digit = u.digit; uBig.normalize();
        BigInt diff = uBig - sub;

        if (diff.sign < 0) {
            --qhat;
            BigInt vShifted = v;
            shiftLimbs(vShifted, j);
            diff = diff + vShifted;
        }

        u.digit = diff.digit;
        u.digit.resize(m + n + 1, 0);

        quotient.digit[j] = static_cast<uint32_t>(qhat);
    }

    quotient.normalize();
    BigInt remainder = shiftBitsRight(u, s);

    quotient.sign = static_cast<int8_t>(lhs.sign * rhs.sign);
    remainder.sign = lhs.sign;
    quotient.normalize();
    remainder.normalize();

    return {quotient, remainder};
}

BigInt operator/(const BigInt &lhs, const BigInt &rhs) {
    return BigInt::divmod(lhs, rhs).first;
}

BigInt operator%(const BigInt &lhs, const BigInt &rhs) {
    return BigInt::divmod(lhs, rhs).second;
}

uint32_t BigInt::charVal(char c) {
    if (c >= '0' && c <= '9') return static_cast<uint32_t>(c - '0');
    if (c >= 'a' && c <= 'f') return static_cast<uint32_t>(c - 'a' + 10);
    if (c >= 'A' && c <= 'F') return static_cast<uint32_t>(c - 'A' + 10);
    throw std::invalid_argument("BigInt: caracter invalid");
}

void BigInt::mulAddSmall(uint32_t mul, uint32_t add) {
    uint64_t carry = add;
    for (auto& c : digit) {
        uint64_t cur = static_cast<uint64_t>(c) * mul + carry;
        c = static_cast<uint32_t>(cur & MOD);
        carry = cur >> base_power;
    }
    while (carry > 0) {
        digit.push_back(static_cast<uint32_t>(carry & MOD));
        carry >>= base_power;
    }
}

std::string BigInt::toDecimal() const {
    if (zero()) return "0";
    std::vector<uint32_t> chunks;
    BigInt cur = *this;
    cur.sign = 1;
    while (!cur.zero()) {
        constexpr uint32_t CHUNK = 1000000000u;
        BigInt q;
        uint32_t r;
        shortDiv(cur, CHUNK, q, r);
        chunks.push_back(r);
        cur = std::move(q);
    }
    std::string out;
    if (sign < 0) out += '-';
    out += std::to_string(chunks.back());
    for (size_t i = chunks.size() - 1; i-- > 0; ) {
        std::string part = std::to_string(chunks[i]);
        out.append(9 - part.size(), '0');
        out += part;
    }
    return out;
}

void BigInt::parseDecimal(const std::string& num, size_t start) {
    static const uint32_t POW10[10] =
        {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};
    size_t i = start;
    while (i < num.size()) {
        size_t take = std::min<size_t>(9, num.size() - i);
        uint32_t chunk = 0;
        for (size_t j = 0; j < take; ++j) {
            char ch = num[i + j];
            if (ch < '0' || ch > '9') throw std::invalid_argument("BigInt: cifra zecimala invalida");
            chunk = chunk * 10 + static_cast<uint32_t>(ch - '0');
        }
        i += take;
        mulAddSmall(POW10[take], chunk);
    }
}

void BigInt::parsePow2(const std::string& num, size_t start, uint32_t b) {
    uint32_t k = b == 2 ? 1 : b == 8 ? 3 : 4;
    size_t ndigits = num.size() - start;
    size_t totalBits = ndigits * k;
    digit.assign((totalBits + base_power - 1) / base_power, 0);
    size_t bitpos = 0;
    for (size_t idx = num.size(); idx-- > start; ) {
        uint32_t d = charVal(num[idx]);
        if (d >= b) throw std::invalid_argument("BigInt: cifra invalida pentru baza");
        size_t limb = bitpos >> 5;
        size_t off = bitpos & 31;
        uint64_t placed = static_cast<uint64_t>(d) << off;
        digit[limb] |= static_cast<uint32_t>(placed & MOD);
        if (placed >> base_power) digit[limb + 1] |= static_cast<uint32_t>(placed >> base_power);
        bitpos += k;
    }
}


std::ostream& operator<<(std::ostream& os, const BigInt& x) {
    return os << x.toDecimal();
}

std::istream& operator>>(std::istream& is, BigInt& x) {
    std::string s;
    is >> s;
    x = BigInt(s);
    return is;
}

void BigInt::shortDiv(const BigInt& u, uint32_t v, BigInt& q, uint32_t& r) {
    q.digit.assign(u.digit.size(), 0);
    uint64_t rem = 0;
    for (size_t i = u.digit.size(); i-- > 0; ) {
        uint64_t cur = (rem << base_power) | u.digit[i];
        q.digit[i] = static_cast<uint32_t>(cur / v);
        rem = cur % v;
    }
    q.normalize();
    r = static_cast<uint32_t>(rem);
}

uint64_t BigInt::toShiftCount(const BigInt& x) {
    if (x.sign < 0)
        throw std::invalid_argument("BigInt: deplasare cu exponent negativ");
    if (x.digit.size() > 2)
        throw std::invalid_argument("BigInt: deplasare prea mare");
    uint64_t v = 0;
    for (size_t i = x.digit.size(); i-- > 0; )
        v = (v << base_power) | x.digit[i];
    return v;
}

BigInt operator<<(const BigInt& lhs, const BigInt& rhs) {
    uint64_t total = BigInt::toShiftCount(rhs);
    if (lhs.zero() || total == 0) return lhs;

    uint64_t limbShift = total / BigInt::base_power;
    auto bitShift = static_cast<uint32_t>(total % BigInt::base_power);

    BigInt result = BigInt::shiftBitsLeft(lhs, bitShift);
    result.sign = lhs.sign;
    if (limbShift > 0) BigInt::shiftLimbs(result, static_cast<size_t>(limbShift));
    result.normalize();
    return result;
}

BigInt operator>>(const BigInt& lhs, const BigInt& rhs) {
    uint64_t total = BigInt::toShiftCount(rhs);
    if (lhs.zero() || total == 0) return lhs;

    uint64_t limbShift = total / BigInt::base_power;
    auto bitShift = static_cast<uint32_t>(total % BigInt::base_power);

    if (limbShift >= lhs.digit.size()) return BigInt{0};

    BigInt truncated = lhs;
    truncated.digit.erase(truncated.digit.begin(),
                           truncated.digit.begin() + static_cast<long>(limbShift));

    BigInt result = BigInt::shiftBitsRight(truncated, bitShift);
    result.sign = lhs.sign;
    result.normalize();
    return result;
}

BigInt BigInt::pow(const BigInt &x, const BigInt &y) {
    if (y.zero()) {
        if (x.zero()) {std::cerr << "zero la zero\n"; return BigInt{};}
        return BigInt{1};
    }
    BigInt result{1};
    BigInt tmp_x{x};
    BigInt tmp_y{y};
    while (tmp_y != 0) {
        if (tmp_y.digit[0]&1) result *= tmp_x;
        tmp_x *= tmp_x;
        tmp_y >>= 1;
    }
    return result;
}