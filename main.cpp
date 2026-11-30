#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include "include/calculator.hpp"

std::vector<Token> tokenize(const std::string& s);

struct TestCase {
    std::string expresie;
    std::string asteptat; // rezultatul asa cum e afisat
};

int main() {
    std::vector<TestCase> teste = {
        {"2+3",              "5"},
        {"8-3",              "5"},
        {"2*3+4",            "10"},
        {"2+3*4",            "14"},
        {"(2+3)*4",          "20"},
        {"2*(3+4)",          "14"},
        {"(1+2)*(3+4)",      "21"},
        {"10/4",             "5/2"},
        {"3.14+1",           "207/50"},
        {".5+.5",            "1"},
        {"((2+3))",          "5"},
        {"100-50-25",        "25"},
        {"2^10",             "1024"},
        {"2^3^2",            "512"},
        {"(2^3)^2",          "64"},
        {"-2^2",             "-4"},
        {"2^-2",             "1/4"},
        {"4^(1/2)",          "2"},
        {"(-27/8)^(1/3)",    "-3/2"},
        {"(4/9)^(-3/2)",     "27/8"},
        {"0^5",              "0"},
        {"i^2",              "-1"},
        {"(1+i)^4",          "-4"},
        {"(1+i)^-1",         "1/2-1/2i"},
        {"7%3",              "1"},
        {"-7%3",             "-1"},
        {"8%3",              "2"},
        {"(5+3i)%(2+i)",     "-1"},
        {"(7+2i)%(2+3i)",    "-2i"},
        {"2*3%4",            "2"},
        {"2i",               "2i"},
        {"-2i",              "-2i"},
        {"3+i",              "3+i"},
        {"3-i",              "3-i"},
        {"(3+4i)*(1-2i)",    "11-2i"},
        {"0xFF",             "255"},
        {"0x10",             "16"},
        {"0xff+1",           "256"},
        {"0o17",             "15"},
        {"0o10*2",           "16"},
        {"0b1010",           "10"},
        {"0b1111+0b1",       "16"},
        {"0xF*0o2",          "30"},
        {"0b100+0x10-0o10",  "12"},
        {"(0xA+0b10)*0o3",   "36"},
    };

    int trecute = 0;
    for (const auto& t : teste) {
        try {
            std::vector<Token> tokens = tokenize(t.expresie);
            complex<rational> rez = calculator::evaluate(tokens);

            std::ostringstream afisat;
            afisat << rez;
            bool ok = afisat.str() == t.asteptat;
            std::cout << (ok ? "  [OK]   " : "  [FAIL] ") << t.expresie
                      << " = " << afisat.str()
                      << " (asteptat " << t.asteptat << ")\n";
            if (ok) trecute++;
        } catch (const std::exception& e) {
            std::cout << "[EROARE] " << t.expresie
                      << " -> " << e.what() << "\n";
        }
    }

    std::cout << "\n" << trecute << "/" << teste.size() << " teste trecute\n";

    std::cout << "\n--- Mod interactiv (linie goala pentru iesire) ---\n";
    std::string linie;
    while (true) {
        std::cout << "> " << std::flush;
        if (!std::getline(std::cin, linie) || linie.empty()) break;
        complex<rational> rez = calculator::evaluate(tokenize(linie));
        std::cout << "= " << rez << "\n";
    }

    return 0;
}