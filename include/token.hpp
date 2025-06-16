// token.hpp
#ifndef TOKEN_HPP
#define TOKEN_HPP

#pragma once
#include <string>

enum TokenType { NUMBER, VARIABLE, OPERATOR, LPAREN, RPAREN, END };

struct Token
{
    TokenType type;
    float value = 0.0f; // for numbers
    char op = 0; // for operators
    std::string name; // for variables
};

#endif // TOKEN_HPP
