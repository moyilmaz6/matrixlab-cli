#ifndef VALUE_HPP
#define VALUE_HPP

#pragma once
#include <variant>
#include "Matrix.hpp"
#include "Vektor.hpp"
#include <iostream>
#include <string>
#include <sstream>

using Value = std::variant<float, Vektor, Matrix>;

Matrix* toMatrix(Value& v);

Vektor* toVektor(Value& v);

float* toFloat(Value& v);

std::string toString(Value& v);

Value fromString(std::string& str);

std::string getName(Value& val);


#endif // VALUE_HPP
