#include "utilities.hpp"


// Interpreter utility functions
Matrix& find(const std::string& id, std::vector<Matrix>& matrices)
{
    for (auto& m : matrices)
    {
        if (m.getId() == id)
        {
            return m;
        }
    }
    throw std::invalid_argument("Non-existing Matrix");
}

Vektor& find(const std::string& id, std::vector<Vektor>& vektors)
{
    for (auto& v : vektors)
    {
        if (v.getId() == id)
        {
            return v;
        }
    }
    throw std::invalid_argument("Non-existing Vektor");
}

void del(const std::string& id, std::vector<Matrix>& matrices)
{
    for (auto it = matrices.begin(); it != matrices.end(); it++)
    {
        if (it->getId() == id)
        {
            matrices.erase(it);
            std::cout << "Matrix deleted." << std::endl;
            return;
        }
    }
    std::cout << "Matrix not found." << std::endl;
}

void del(const std::string& id, std::vector<Vektor>& vektors)
{
    for (auto it = vektors.begin(); it != vektors.end(); it++)
    {
        if (it->getId() == id)
        {
            vektors.erase(it);
            std::cout << "Vector deleted." << std::endl;
            return;
        }
    }
    std::cout << "Vector not found." << std::endl;
}

void list(const std::vector<Matrix>& matrices)
{
    std::cout << "Matrices: ";
    for (auto& m : matrices)
    {
        std::cout << m.getId() + " ";
    }
    std::cout << '\n';
}

void list(const std::vector<Vektor>& vektors)
{
    std::cout << "Vektors: ";
    for (auto& v : vektors)
    {
        std::cout << v.getId() + " ";
    }
    std::cout << '\n';
}

void saveVektor(const Vektor& vektor, std::vector<Vektor>& vektors)
{
    for (auto& v : vektors)
    {
        if (v.getId() == vektor.getId())
        {
            v = vektor;
            return;
        }
    }
    vektors.push_back(vektor);
}

void saveMatrix(const Matrix& matrix, std::vector<Matrix>& matrices)
{
    for (auto& m : matrices)
    {
        if (m.getId() == matrix.getId())
        {
            m = matrix;
            return;
        }
    }
}

// Type deducing glue code that checks the first char for to decide wether the string is an object or a variable
// then if it's an object it will determine the type of the object as m or v
std::string typeDeduce(const std::string& str)
{
    std::string newStr = str;
    if (str[0] == 'o')
    {
        int count = 0;
        for (const char i : str)
        {
            if (i == ';') { count++; }
        }
        if (count == 1)
        {
            newStr[0] = 'v';
        }
        else
        {
            newStr[0] = 'm';
        }
    }
    if (str[0] == 'v')
    {
        newStr[0] = 'f';
    }
    return str;
}

// Parsing helpers
std::vector<float> readVector(const std::string& str)
{
    std::stringstream numStream(str);
    float num;
    std::vector<float> vek;
    while (numStream >> num)
    {
        vek.push_back(num);
    }
    return vek;
}
std::string discardFirstLine(const std::string& str)
{
    std::stringstream ss(str);
    std::string line;
    std::getline(ss, line);
    std::ostringstream remaining;
    while (std::getline(ss, line))
    {
        remaining << line << '\n';
    }
    return remaining.str();
}
