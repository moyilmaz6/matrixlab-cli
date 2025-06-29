#include "lexer.hpp"

// Constructor initializes the input string and sets the position to the start
Lexer::Lexer(const std::string& s) : input(s), pos(0)
{
}

Token Lexer::next_token()
{
    // skip whitespace
    while (pos < input.size() && (isspace(input[pos]) || input[pos] == ','))
    {
        pos++;
    }
    // check for end of input
    if (pos >= input.size()) return {END};
    // check for number
    if (isdigit(input[pos]))
    {
        size_t start = pos;
        while (pos < input.size() && (isdigit(input[pos]) || input[pos] == '.'))
        {
            pos++;
        }
        float value = std::stof(input.substr(start, pos - start));
        return {NUMBER, value};
    }
    // check for variable
    if (isalpha(input[pos]) || input[pos] == '_')
    {
        std::string name;
        while (pos < input.size() && (std::isalnum(input[pos]) || input[pos] == '_'))
        {
            name += input[pos++];
        }
        return {VARIABLE, 0.0f, 0, name};
    }
    // check parantheses
    if (input[pos] == '(') return {LPAREN, 0.0f, input[pos++]};
    if (input[pos] == ')') return {RPAREN, 0.0f, input[pos++]};
    // check for operators
    if (strchr("+-*/^", input[pos]))
    {
        char op = input[pos++];
        return {OPERATOR, 0.0f, op};
    }

    throw std::runtime_error("Unexpected character: " + std::string(1, input[pos]));
}
