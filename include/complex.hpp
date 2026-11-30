//
// Created by VIK on 7/3/2026.
//

#ifndef POLINOAME_COMPLEX_HPP
#define POLINOAME_COMPLEX_HPP

#include <concepts>
#include <optional>
#include <cmath>
#include <string>
#include <sstream>
#include <istream>
#include <ostream>

#include "exact_divide.hpp"
#include "rational.hpp"

template<typename T>
concept este_numeric =
    std::default_initializable<T> &&
    requires(T a, T b) {
        { a + b }  -> std::convertible_to<T>;
        { a - b }  -> std::convertible_to<T>;
        { -a }     -> std::convertible_to<T>;
        { a * b }  -> std::convertible_to<T>;
    { a / b }  -> std::convertible_to<T>;
        { a == b } -> std::convertible_to<bool>;
        { a != b } -> std::convertible_to<bool>;
    };

template<typename T>
concept has_modulo = requires(T a, T b) { {a % b} -> std::convertible_to<T>;};

template<typename T> requires este_numeric<T>
class complex {
    T r, i;


    [[nodiscard]] T abs2() const {
        return r * r + i * i;
    }

    static T rotunjire_impartire(T num, T N) {
        if (num >= T{}) return (num + N / 2) / N;
        return -((-num + N / 2) / N);
    }

public:
    complex() = default;
    complex(T r) : r(r), i() {}
    complex(T r, T i) : r(r), i(i) {}
    explicit operator T() const
    {
        if (i != 0) std::cerr << "Parte imaginara nenula. Aceasta va fi pierdutaQ\n";
        return r;
    }

    [[nodiscard]] T abs() const requires std::is_arithmetic_v<T> {
        return std::sqrt(abs2());
    }

    [[nodiscard]] const T& real() const { return r; }
    [[nodiscard]] const T& imag() const { return i; }
    [[nodiscard]] complex conjugate() const { return {r, -i}; }

    friend std::optional<complex> try_exact_divide(complex a, complex b) {
        complex bc = b.conjugate(), num = a * bc, den = b * bc;
        T N = den.r;
        auto qr = try_exact_divide(num.r, N);
        auto qi = try_exact_divide(num.i, N);
        if (!qr || !qi) return std::nullopt;
        return complex{*qr, *qi};
    }


    friend complex operator+(complex a, complex b) { return {a.r + b.r, a.i + b.i}; }
    friend complex operator-(complex a)            { return {-a.r, -a.i}; }
    friend complex operator-(complex a, complex b) { return a + (-b); }
    friend complex operator*(complex a, complex b) { return {a.r * b.r - a.i * b.i, a.r * b.i + a.i * b.r}; }

    friend complex operator+(complex a, T b) {return {a.r + b, a.i}; }
    friend complex operator+(T a, complex b) {return {b.r + a, b.i}; }
    friend complex operator-(complex a, T b) {return a + (-b);}
    friend complex operator-(T a, complex b) {return -(b - a); }
    friend complex operator*(complex a, T b) {return {a.r * b, a.i * b}; }
    friend complex operator*(T a, complex b) {return b * a;}

    friend complex operator/(complex a, complex b) {
        T denom = b.abs2();
        return complex{(a.r * b.r + a.i * b.i) / denom,
                       (a.i * b.r - a.r * b.i) / denom};
    }

    friend complex operator/(complex a, T b) {return a/complex{b};}
    friend complex operator/(T a, complex b) {return complex{a}/b;}



    friend complex operator%(complex a, complex b) requires has_modulo<T> {
        if (b == complex{}) {
            std::cerr << "Modulo division by zero\n";
            return complex{};
        }
        // numere reale: restul obisnuit, cu semnul deimpartitului (ca in C++)
        if (a.i == T{} && b.i == T{}) return complex{a.r % b.r};
        complex bc = b.conjugate();
        T N = (b * bc).r;

        // catul rotunjit la cel mai apropiat intreg; (num - rem) / den e exact si pentru T = rational
        auto round_div = [](T num, T den) -> T {
            T rem = num % den;
            T q = (num - rem) / den;
            if (rem < T{}) rem = -rem;
            if (T{2} * rem >= den) {
                q += (num >= T{}) ? T{1} : -T{1};
            }
            return q;
        };

        complex p = a * bc;
        complex q{round_div(p.r, N), round_div(p.i, N)};
        return a - q * b;
    }



    friend bool operator==(complex a, complex b) { return a.r == b.r && a.i == b.i; }
    friend bool operator!=(complex a, complex b) { return !(a == b); }

    complex& operator+=(complex z) { r += z.r; i += z.i; return *this; }
    complex& operator-=(complex z) { r -= z.r; i -= z.i; return *this; }
    complex& operator*=(complex z) { return (*this = *this * z); }
    complex& operator/=(complex z) { return (*this = *this / z); }
    complex& operator%=(complex z) requires std::integral<T> { return (*this = *this % z); }

    friend std::ostream& operator<<(std::ostream& os, complex z) {
        if (z.i == T{}) return os << z.r;
        bool neg = z.i < T{};
        if (z.r != T{}) os << z.r << (neg ? "-" : "+");
        else if (neg) os << "-";
        T m = neg ? -z.i : z.i;
        if (m != T{1}) os << m;
        return os << "i";
    }

    friend std::istream& operator>>(std::istream& is, complex& z) {
        std::string s;
        if (!(is >> s)) return is;                 // un token: "3+4i", "-i", "5", ...
        auto parseT = [](const std::string& tok) -> T {
            T v{}; std::istringstream ss(tok); ss >> v; return v;
        };
        size_t ipos = s.find('i');
        if (ipos == std::string::npos) {           // pur real
            z = complex{parseT(s), T{}};
            return is;
        }
        size_t split = std::string::npos;
        for (size_t k = ipos; k-- > 0; )
            if (s[k] == '+' || s[k] == '-') { split = k; break; }

        std::string repart, impart;
        if (split == std::string::npos) { repart = ""; impart = s.substr(0, ipos); }
        else { repart = s.substr(0, split); impart = s.substr(split, ipos - split); }

        T real = repart.empty() ? T{} : parseT(repart);
        T imag;
        if (impart.empty() || impart == "+") imag = T{1};
        else if (impart == "-")              imag = -T{1};
        else                                 imag = parseT(impart);

        z = complex{real, imag};
        return is;
    }
};

// unitate imaginara ca literal utilizator: permite  1 + 2_i,  3 - 4_i  etc.
inline complex<int>    operator""_i(unsigned long long v) { return complex<int>{0, static_cast<int>(v)}; }
inline complex<double> operator""_i(long double v)        { return complex<double>{0.0, static_cast<double>(v)}; }

#endif //POLINOAME_COMPLEX_HPP