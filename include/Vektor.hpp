// Refactored Vektor.hpp
#ifndef VEKTOR_HPP
#define VEKTOR_HPP

#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <stdexcept>

class Vektor
{
private:
    std::string id;
    std::vector<float> vektor;

public:
    // Constructors
    Vektor();
    explicit Vektor(const std::string& id);
    Vektor(const std::string& id, int size);
    Vektor(const std::string& id, const std::vector<float>& vektor);

    // Accessors
    std::string getId() const;
    void setId(const std::string& newId);
    std::vector<float> getVektor() const;
    void setVektor(const std::vector<float> &newVektor);
    int size() const;
    float& operator[](int index);
    float operator[](int index) const;

    // Iterators
    std::vector<float>::iterator begin();
    std::vector<float>::iterator end();
    std::vector<float>::const_iterator begin() const;
    std::vector<float>::const_iterator end() const;

    // Operations
    float dot(const Vektor& other) const;
    Vektor cross(const Vektor& other) const;
    float magnitude() const;
    Vektor normalize() const;

    // Arithmetic
    Vektor operator+(const Vektor& other) const;
    Vektor operator-(const Vektor& other) const;
    Vektor operator*(float scalar) const;
    Vektor operator/(float scalar) const;
    Vektor operator-() const;

    // Utility
    void print(std::ostream& out = std::cout) const;
    static Vektor fromString(const std::string& id, const std::string& str);
    std::string toString() const;
    bool operator==(const Vektor& other) const;
};

//std::ostream& operator<<(std::ostream& os, const Vektor& vektor);

#endif // VEKTOR_HPP
