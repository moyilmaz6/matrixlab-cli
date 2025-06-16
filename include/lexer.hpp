// lexer.hpp
#ifndef LEXER_HPP
#define LEXER_HPP


#pragma once
#include "token.hpp"
#include <iostream>
#include <string>
#include <cctype>
#include <cstring>
#include <stdexcept>

class Lexer
{
private:
    const std::string& input;
    size_t pos;

public:
    Lexer(const std::string& source);

    Token next_token();
};

#endif // LEXER_HPP
