// Refactored Functions.hpp
#ifndef UTILITIES_HPP
#define UTILITIES_HPP

#pragma once
#include <vector>
#include <string>
#include <sstream>
#include "Matrix.hpp"
#include "Vektor.hpp"
#include "value.hpp"
#include "algorithm"

// Interpreter utility functions
Matrix& find(const std::string& id, std::vector<Matrix>& matrices);
Vektor& find(const std::string& id, std::vector<Vektor>& vektors);
void del(const std::string& id, std::vector<Matrix>& matrices);
void del(const std::string& id, std::vector<Vektor>& vektors);
void list(const std::vector<Matrix>& matrices);
void list(const std::vector<Vektor>& vektors);
void saveVektor(const Vektor& vektor, std::vector<Vektor>& vektors);
void saveMatrix(const Matrix& matrix, std::vector<Matrix>& matrices);
std::string typeDeduce(const std::string& str);

// Parsing helpers
std::vector<float> readVector(const std::string& str);
std::string discardFirstLine(const std::string& str);

#endif // UTILITIES_HPP
