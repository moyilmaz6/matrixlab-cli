#ifndef PARSER_HPP
#define PARSER_HPP

#pragma once
#include "Matrix.hpp"
#include "Vektor.hpp"
#include "utilities.hpp"
#include "lexer.hpp"
#include "value.hpp"
#include <unordered_map>
#include <map>
#include <variant>
#include <cmath>
#include <stdexcept>

class Parser
{
private:
    Lexer lexer;
    Token current;
    std::unordered_map<std::string, Value>& symbols;
    std::map<char, int> binding_power;

    void advance();
    int lbp();

    Value nud();
    Value led(Value left);

public:
    Parser(const std::string& input, std::unordered_map<std::string, Value>& symbols);
    Value expression(int rbp = 0);
    Token get_current_token() const;
    //Value parse(std::string& str, std::unordered_map<std::string, Value>& symbols, bool print);
};


Value eval(const std::string& str, std::unordered_map<std::string, Value>& symbols, bool print = false);


#endif // PARSER_HPP
