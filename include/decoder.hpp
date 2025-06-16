#ifndef DECODER_HPP
#define DECODER_HPP

#pragma once

#include <iostream>
#include <stack>
#include <string>
#include <vector>
#include <unordered_set>
#include <algorithm>

class Functions
{
public:
    std::string name;
    std::string arg_expr;
    std::string original;
    int startPos{};
    int endPos{};

    Functions(std::string& name, std::string& arg_expr, std::string& original, int& startPos, int& endPos);
};

class Decoder
{
    std::string str;
    std::unordered_set<std::string> keywords;

public:
    std::vector<Functions> decode(const std::string& input, const std::unordered_set<std::string>& functionNames);
    Decoder() = default;
    Decoder(const std::string& str, const std::unordered_set<std::string>& keywords);
};

#endif // DECODER_HPP
