#ifndef POLINOAME_EXACT_DIVIDE_H
#define POLINOAME_EXACT_DIVIDE_H
// Punctul de customizare comun pentru "impartire exacta".
// Built-in: definit aici. Tipuri proprii: isi pun propriul try_exact_divide (gasit prin ADL).
#include <optional>
#include <concepts>

template <std::floating_point T>
std::optional<T> try_exact_divide(T a, T b) {
    if (b == T{}) return std::nullopt;
    return a / b;
}

template <std::integral T>
std::optional<T> try_exact_divide(T a, T b) {
    if (b != T{} && a % b == T{}) return a / b;
    return std::nullopt;
}
#endif