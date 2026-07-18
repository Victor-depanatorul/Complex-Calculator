#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include "include/calculator.hpp"

std::vector<Token> tokenize(const std::string& s);

struct TestCase {
    std::string expresie;
    double asteptat;
};

int main() {
    std::vector<TestCase> teste = {
        {"2+3",              5.0},
        {"8-3",              5.0},
        {"2*3+4",            10.0},
        {"2+3*4",            14.0},
        {"2+3*4^2",          50.0},
        {"(2+3)*4",          20.0},
        {"2*(3+4)",          14.0},
        {"(1+2)*(3+4)",      21.0},
        {"10/4",             2.5},
        {"3.14+1",           4.14},
        {".5+.5",            1.0},
        {"2^3^2",            512.0},
        {"((2+3))",          5.0},
        {"100-50-25",        25.0},

        {"0xFF",             255.0},
        {"0x10",             16.0},
        {"0xff+1",           256.0},
        {"0o17",             15.0},
        {"0o10*2",           16.0},
        {"0b1010",           10.0},
        {"0b1111+0b1",       16.0},
        {"0xF*0o2",          30.0},
        {"0b100+0x10-0o10",  12.0},
        {"(0xA+0b10)*0o3",   36.0},
    };

    int trecute = 0;
    for (const auto& t : teste) {
        try {
            std::vector<Token> tokens = tokenize(t.expresie);
            double rez = calculator::evaluate(tokens);

            bool ok = std::abs(rez - t.asteptat) < 1e-9;
            std::cout << (ok ? "[OK]  " : "[FAIL]")
                      << "  " << t.expresie
                      << " = " << rez
                      << " (asteptat " << t.asteptat << ")\n";
            if (ok) ++trecute;
        } catch (const std::exception& e) {
            std::cout << "[EROARE] " << t.expresie
                      << " -> " << e.what() << "\n";
        }
    }

    std::cout << "\n" << trecute << "/" << teste.size() << " teste trecute\n";

    std::cout << "\n--- Mod interactiv (linie goala pentru iesire) ---\n";
    std::string linie;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, linie) || linie.empty()) break;
        try {
            std::cout << "= " << calculator::evaluate(tokenize(linie)) << "\n";
        } catch (const std::exception& e) {
            std::cout << "Eroare: " << e.what() << "\n";
        }
    }

    return 0;
}