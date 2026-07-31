cmake_minimum_required(VERSION 4.1)
project(Polinoame)

set(CMAKE_CXX_STANDARD 26)

add_executable(Polinoame main.cpp
        include/polinom.hpp
        include/modulo.hpp
        src/rational.cpp
        include/rational.hpp
        include/complex.hpp
        include/exact_divide.hpp
        src/calculator.cpp
        include/calculator.hpp
        src/BigInt.cpp
        include/BigInt.hpp)
