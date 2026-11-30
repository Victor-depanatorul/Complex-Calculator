cmake_minimum_required(VERSION 3.25)
project(Complex-Calculator CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Complex-Calculator main.cpp
        src/rational.cpp
        include/rational.hpp
        include/complex.hpp
        include/exact_divide.hpp
        src/calculator.cpp
        include/calculator.hpp
        src/BigInt.cpp
        include/BigInt.hpp)
