//
// Created by Adami on 9/1/2026.
//

#pragma once
#include <vector>
#include <iostream>
#include <concepts>

template <typename T>
concept Numeric = requires(T a, T b) {
    { a + b } -> std::convertible_to<T>;
    { a - b } -> std::convertible_to<T>;
    { a * b } -> std::convertible_to<T>;
    { a / b } -> std::convertible_to<T>;
};

template <Numeric T>
class Matrix{
    public:


    ~Matrix();

    Matrix(const std::vector<T>& data, int rows, int cols);

    T get(int row, int col) const;

    T* getPtr(int row, int col);

    T& getRef(int row, int col);

    const int getRows();

    const int getCols();

    void set(T element, int row, int col);

    void set(const std::vector<T>& data);

    void pushBack(T element);

    void switchRows(int const row1,  int const row2);

    void scalingRow(int const row, int const factor);

    void scalingRow(int const row, T const factor);

    void addRow(int const row1, int const row2);

    void gaussianElimination(int const row1, int const row2, T scale);

    void clear();

    void transpose();

    template <Numeric U>
    friend std::ostream& operator<<(std::ostream& os, const Matrix<U>& matrix);
    template <Numeric U>
    friend bool operator==(Matrix<U> const& matrix, Matrix<U> const& matrix2);

private:
    int rows;
    int cols;
    std::vector<T> data;
};

#include "Matrix.cpp"