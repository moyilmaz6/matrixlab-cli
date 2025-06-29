#ifndef WRAP_HPP
#define WRAP_HPP

#include <string>
#include <unordered_set>
#include <ostream>
#include "ST.hpp"
#include "interpreter.hpp"

void run(std::string& str, SymbolTable& ST, const std::unordered_set<std::string>& keywords, bool print, std::ostream& out = std::cout);

#endif //WRAP_HPP