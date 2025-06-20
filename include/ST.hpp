#ifndef ST_HPP
#define ST_HPP

#pragma once
#include "parser.hpp"
#include "Matrix.hpp"
#include "Vektor.hpp"
#include "value.hpp"
#include <iostream>
#include <unordered_map>
#include <variant>
#include <string>
#include <stdexcept>

class SymbolTable
{
private:
    std::unordered_map<std::string, Value> symbols;
    SymbolTable* user = nullptr;

public:
    SymbolTable();

    // Value& update(const std::string& key, const Value& val);
    Value& operator[](const std::string& key);
    Value& operator[](const Value& val);

    void setUser(SymbolTable* user);
    SymbolTable& getUser() const;
    void syncUser(const std::string& key, const Value& val);

    std::unordered_map<std::string, Value>& getTable();
    bool contains(const std::string& key) const;
    void clear();
    void dump(std::ostream& out = std::cout) const;
    void list(std::ostream& out = std::cout) const;
    void toFile(std::ostream& out = std::cout) const;
    void fromFile(std::istream& in = std::cin) const;
    void remove(const std::string& key);
    void print(const std::string& key, std::ostream& out = std::cout) const;

    bool isTempVar(const std::string &key) const;
    bool isMatrix(const std::string& key) const;
    bool isVektor(const std::string& key) const;
    bool isNumber(const std::string& key) const;
};

#endif // ST_HPP
