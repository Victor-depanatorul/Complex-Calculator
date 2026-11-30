//
// Created by VIK on 7/3/2026.
//

#include "../include/rational.hpp"

#include <iostream>
#include <sstream>

BigInt rational::gcd(BigInt a, BigInt b) {
    while (!b.zero()) {
        BigInt r = a%b;
        a = b;
        b = r;
    }
    return a;
}

void rational::simplifica(BigInt& a, BigInt& b) {
    if (b.zero()) {
        std::cerr << "Cannot divide by zero Automatically converting the denominator to one\n";
        b = 1;
        return;
    }
    BigInt d = gcd(a, b);
    if (d == 0) d = 1;
    a /= d; b /= d;
}

rational rational::invers() const {
    BigInt n = numitor, d = numarator;
    if (d.zero()) {std::cerr << "Impartire la 0\n"; return rational{};}
    return rational{n, d};
}

rational::rational(const std::string &big_fp) {
    size_t pos = big_fp.find('.');
    if (pos == std::string::npos) {numarator = BigInt{big_fp}; numitor = BigInt{1};}
    else {
        std::string p1 = big_fp.substr(0, pos);
        if (pos + 1 < big_fp.size()) {
            std::string p2 = big_fp.substr(pos + 1);
            p1.append(p2);
            std::string s_numitor = "1";
            for (size_t i = 0; i < p2.size(); ++i) {s_numitor.push_back('0');}

            numarator = BigInt{p1};
            numitor = BigInt{s_numitor};
            simplifica(numarator, numitor);
        }
        else {numarator = BigInt{p1}; numitor = BigInt{1};}
        simplifica(numarator, numitor);
    }
}

rational operator+(const rational& a, const rational& b) {
    if (a.numitor == b.numitor) return rational{a.numarator + b.numarator, a.numitor};
    BigInt d = a.numarator * b.numitor + b.numarator * a.numitor;
    BigInt i = a.numitor * b.numitor;
    return rational{d, i};
}

rational operator-(const rational& a) {
    return rational{-a.numarator, a.numitor};
}

rational operator-(const rational& a, const rational& b) {
    return a + (-b);
}

rational operator*(const rational& a, const rational& b) {
    if (a.is_int() && b.is_int()) return rational{a.numarator * b.numarator};
    rational aux1 = a, aux2 = b;
    rational::simplifica(aux1.numarator, aux2.numitor);
    rational::simplifica(aux2.numarator, aux1.numitor);
    return rational{aux1.numarator * aux2.numarator, aux1.numitor * aux2.numitor};
}

rational operator/(const rational& a, const rational& b) {
    return a * b.invers();
}

rational operator%(const rational& a, const rational& b) {
    if (!a.is_int() || !b.is_int()) {std::cerr << "Nu se poate aplica operatorul % pe float-uri\n"; return rational{}; }
    if (b == rational{0}) {std::cerr << "Modulo la zero\n"; return rational{};}
    return rational{static_cast<BigInt>(a) % static_cast<BigInt>(b)};

}
rational &rational::operator+=(const rational& a) {
    return (*this = *this + a);
}

rational &rational::operator-=(const rational& a) {
    return (*this = *this - a);
}

rational &rational::operator*=(const rational& a) {
    return (*this = *this * a);
}

rational &rational::operator/=(const rational& b) {
    return (*this = *this / b);
}

rational rational::operator++() {
    return (*this += 1);
}

rational rational::operator++(int) {
    rational aux = *this;
    ++*this;
    return aux;
}

rational rational::operator--() {
    return (*this -= 1);
}

rational rational::operator--(int) {
    rational aux = *this;
    --*this;
    return aux;
}

std::ostream &operator<<(std::ostream &os, const rational& a) {
    if (a.numitor == 1) return os << a.numarator;
    return os << a.numarator << "/" << a.numitor;
}

std::istream &operator>>(std::istream &is, rational &a) {
    std::string line;
    is >> line;
    BigInt d = BigInt(line.substr(0, line.find('/')));
    BigInt i = BigInt(line.substr(line.find('/') + 1));
    a = rational(d, i);
    return is;
}

bool operator<=(const rational& a, const rational& b) {
    return a.numarator * b.numitor <= a.numitor * b.numarator;
}

bool operator>(const rational& a, const rational& b) {
    return !(a<=b);
}

bool operator==(const rational& a, const rational& b) {
    return  a.numarator == b.numarator && a.numitor == b.numitor;
}

bool operator!=(const rational& a, const rational& b) {
    return !(a==b);
}

bool operator<(const rational& a, const rational& b) {
    return b > a;
}

bool operator>=(const rational& a, const rational& b) {
    return b <= a;
}

std::optional<rational> rational::pow(const rational &a, const rational &b) {
    if (a == rational{}) {
        if (b > rational{}) return rational{};
        std::cerr << "0 la o putere nepozitiva nu este definit\n";
        return std::nullopt;
    }
    rational baza{a}, exponent{b};
    if (exponent < rational{}) { baza = baza.invers(); exponent = -exponent; }

    bool bazaNegativa = baza.numarator < BigInt{0};
    if (bazaNegativa && exponent.numitor % BigInt{2} == BigInt{0}) {
        std::cerr << "Radacina de ordin par dintr-un numar negativ nu exista in R\n";
        return std::nullopt;
    }
    BigInt magNum = bazaNegativa ? -baza.numarator : baza.numarator;

    BigInt targetNum = BigInt::pow(magNum, exponent.numarator);
    BigInt targetDen = BigInt::pow(baza.numitor, exponent.numarator);

    auto radacinaExacta = [](const BigInt& target, const BigInt& q) -> std::optional<BigInt> {
        if (q == BigInt{1}) return target;
        BigInt st{1}, dr{target};
        while (st <= dr) {
            BigInt mid = (dr + st) >> 1;
            BigInt crt = BigInt::pow(mid, q);
            if (crt == target) return mid;
            if (crt < target) st = mid + 1;
            else dr = mid - 1;
        }
        return std::nullopt;
    };

    auto num = radacinaExacta(targetNum, exponent.numitor);
    auto den = radacinaExacta(targetDen, exponent.numitor);
    if (!num || !den) {
        std::cerr << "Rezultatul este irational (inca neimplementat)\n";
        return std::nullopt;
    }

    rational res;
    res.numarator = bazaNegativa ? -*num : *num;
    res.numitor = *den;
    return res;
}
