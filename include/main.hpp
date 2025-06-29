#ifndef MAIN_HPP
#define MAIN_HPP

#pragma once
#include "parser.hpp"
#include "Matrix.hpp"
#include "Vektor.hpp"
#include "tests.hpp"
#include "interpreter.hpp"
#include "ST.hpp"
#include <iostream>
#include <unordered_set>
#include <variant>

void run(std::string& str, SymbolTable& ST, const std::unordered_set<std::string>& keywords, bool print, std::ostream& out = std::cout);
void program(SymbolTable& ST, const std::unordered_set<std::string>& keywords);

#endif //MAIN_HPP
