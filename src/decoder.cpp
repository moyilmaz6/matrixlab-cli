#include "decoder.hpp"

Functions::Functions(std::string& name, std::string& arg_expr, std::string& original, int& startPos, int& endPos)
{
    this->name = name;
    this->arg_expr = arg_expr;
    this->original = original;
    this->startPos = startPos;
    this->endPos = endPos;
}

Decoder::Decoder(const std::string& str, const std::unordered_set<std::string>& keywords)
{
    this->str = str;
    this->keywords = keywords;
}

std::vector<Functions> Decoder::decode(const std::string& input, const std::unordered_set<std::string>& functionNames)
{
    std::vector<Functions> result;
    std::stack<int> parenStack;

    for (int i = 0; i < input.size(); ++i)
    {
        if (std::isalpha(input[i]))
        {
            int nameStart = i;
            while (i < input.size() && (std::isalnum(input[i]) || input[i] == '_')) i++;
            std::string name = input.substr(nameStart, i - nameStart);

            // check if it's a known function and followed by '('
            if (functionNames.count(name) && i < input.size() && input[i] == '(')
            {
                parenStack.push(i); // push index of '('
                int funcStart = nameStart;

                // Now find the matching closing ')'
                int depth = 1;
                int j = i + 1;
                while (j < input.size() && depth > 0)
                {
                    if (input[j] == '(') depth++;
                    else if (input[j] == ')') depth--;
                    j++;
                }

                if (depth == 0)
                {
                    int funcEnd = j - 1;
                    std::string arg_expr = input.substr(i + 1, funcEnd - i - 1);
                    std::string full = input.substr(funcStart, funcEnd - funcStart + 1);
                    result.emplace_back(name, arg_expr, full, funcStart, funcEnd);
                    i = funcEnd; // jump forward to skip over parsed function
                }
            }
        }
    }

    // Sort from inner to outer (deepest first)
    std::sort(result.begin(), result.end(), [](const Functions& a, const Functions& b)
    {
        return a.startPos > b.startPos;
    });

    return result;
}
