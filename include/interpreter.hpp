#ifndef INTERPRETER_HPP
#define INTERPRETER_HPP

#pragma once
#include <vector>
#include <string>
#include <regex>
#include "Matrix.hpp"
#include "Vektor.hpp"
#include "parser.hpp"
#include "utilities.hpp"
#include "value.hpp"
#include "ST.hpp"
#include "decoder.hpp"
#include <unordered_set>

class Interpreter
{
private:
    std::string expr;
    SymbolTable symbols;
    std::string left;
    std::string right;

public:
    Interpreter(std::string& str, SymbolTable& ST);

    static constexpr size_t hashFunctionName(const char* str);
    std::string evaluateFunction(const std::string& func, const std::string& val, SymbolTable& ST);
    std::string interpret(std::string& str, SymbolTable& ST, const std::unordered_set<std::string>& keywords);
    void splitString();
    bool isArithmeticExpression(const std::string& expr);
    bool containsFunc(const std::string& expr);
    std::string evaluateArgument(std::string& argExpr, SymbolTable& ST,
                                 const std::unordered_set<std::string>& keywords);
    // Utility wrapper
    friend Value solve(std::string& str, SymbolTable& ST, std::unordered_set<std::string> keywords);
    std::string generateTempVar();
};

Value solve(std::string& str, SymbolTable& ST, std::unordered_set<std::string> keywords);


#endif // INTERPRETER_HPP
