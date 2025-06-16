// Refactored Matrix.hpp
#ifndef MATRIX_HPP
#define MATRIX_HPP

#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>
#include <cmath>
#include <algorithm>
#include <cstdlib>

#include "Vektor.hpp"

class Matrix
{
private:
    std::string id;
    std::vector<std::vector<float>> matrix;

    void add(int row1, int row2);
    void multiply(int row, float scalar);

public:
    // Constructors
    Matrix();
    explicit Matrix(const std::string& id);
    Matrix(const std::string& id, int rows, int cols);
    Matrix(const std::string& id, const std::vector<std::vector<float>>& matrix);
    explicit Matrix(const std::vector<Vektor>& vektors);

    // Accessors
    std::string getId() const;
    void setId(const std::string& newId);
    int rows() const;
    int cols() const;
    std::vector<float> getRow(int row) const;
    void setRow(int row, std::vector<float> newRow);
    std::vector<float> getCol(int col) const;
    void setCol(int col, std::vector<float> newCol);
    void swapRow(int row1, int row2);
    void swapCol(int col1, int col2);
    float& operator()(int row, int col); // write
    float operator()(int row, int col) const; // read

    // Matrix Operations
    Matrix transpose() const;
    Matrix inverse() const;
    float det() const;
    float trace() const;
    Matrix cofactor() const;
    Matrix rref() const;
    Matrix identity() const;
    Matrix copy() const;
    Matrix getMinor(int row, int col) const; // exclude given row and column
    Matrix sub(int r1, int r2, int c1, int c2) const; // create a custom submatrix
    Matrix reShape(int rows, int cols) const; // undefined
    Matrix qr() const; // undefined
    Matrix svd() const; // undefined

    // Arithmetic
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Matrix operator/(const Matrix& other) const;
    Matrix operator*(float scalar) const;
    friend Matrix operator*(float scalar, const Matrix& matrix);
    Matrix operator/(float scalar) const;
    Matrix operator-() const;

    // Utility
    void print(std::ostream& out = std::cout) const;
    static Matrix zeros(int row, int col);
    static Matrix ones(int row, int col);
    static Matrix random(int row, int col, int range = 100);
    static Matrix eye(int size);
    static Matrix fromString(const std::string& id, const std::string& str);
    static Matrix fromString(const std::string& id, const std::string& str, int rows, int cols);
    std::string toString() const;
    bool isSquare() const;
    bool operator==(const Matrix& other) const;
    float cross() const;
    float dot(const std::vector<float>& v1, const std::vector<float>& v2) const;
};

//std::ostream& operator<<(std::ostream& os, const Matrix& matrix);

#endif // MATRIX_HPP
