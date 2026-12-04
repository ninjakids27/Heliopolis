//
// Created by Adami on 9/1/2026.
//

#include "Matrix.h"
#include "../ANSI_COLORS.h"
#include <cmath>
#include <stdexcept>

// this may be redudant but the std library doesn't have
template <Numeric T>
void rounding(T& input) {

}
template <Numeric T>
void abs(T& input) {

}
double epsilon = 1e-9; // tolerance metric change if issues arise
template <Numeric T>
void tolerance(T& input) {
    input = (std::abs(input - std::round(input))) < epsilon ? std::round(input) : input;
}

template <Numeric T>
Matrix<T>::Matrix(const std::vector<T>& data, int rows, int cols) : data(data), rows(rows), cols(cols) {
    if (data.size() != rows * cols) {
        throw std::invalid_argument(
            ansi::formats::error("data length does not match to the amount of entries in matrix"));
    }
}

template <Numeric T>
T Matrix<T>::get(int const row, int const col) const {
    if (row < 0 || row > this->rows || col < 0 || col > this->cols) {
        throw std::out_of_range(ansi::formats::error("Matrix index out of bounds"));
    }
    int const entry { row * this->cols + col };
    return data[entry];
}

template <Numeric T>
T* Matrix<T>::getPtr(int const row, int const col) {
    int const entry { row * this->cols + col};
    if (this->data.size() < entry) {
        throw std::invalid_argument("Entry goes out of bounds for data provided");
    }
    return &data[entry];
}

template <Numeric T>
T& Matrix<T>::getRef(int const row, int const col) {
    T& result = data[row * cols + col];
    return result;
}

template <Numeric T>
void Matrix<T>::set(T element, const int row,const int col) {
    const int index {row * cols + col};
    data[index] = (index < data.size()) ? element :
    throw std::out_of_range(ansi::formats::error("Rows and or Columns are out of bounds"));

}

template <Numeric T>
void Matrix<T>::set(const std::vector<T>& data) {
    if (data.size() != this->rows * this->cols) {
        throw std::invalid_argument(ansi::formats::error("Vector length does not match to the amount of entries in the matrix"));
    }
    this->data = data;
}

template <Numeric T>
void Matrix<T>::pushBack(T element) {
    this->data.push_back(element);
}


template <Numeric T>
Matrix<T>::~Matrix() {
     data.clear();
}

template <Numeric T>
void Matrix<T>::switchRows(int const row1,  int const row2) {
    for (int i = 0; i < this->cols; i++) {
        std::swap(this->getRef(row1, i), this->getRef(row2, i));
    }
};

template <Numeric T>
void Matrix<T>::scalingRow(int const row, T const factor) {
    for (int i = 0; i < this->cols; i++) {
        this->set(this->get(row,i)*factor, row, i);
    }
};



template <Numeric T>
void Matrix<T>::scalingRow(int const row, int const factor) {
    T value;
    for (int i = 0; i < this->cols; i++) {
        value = this->get(row,i)*factor;
        tolerance(value);
        this->set(value, row, i);
    }
};

template <Numeric T>
std::ostream& operator<<(std::ostream& os, const Matrix<T>& matrix) {
    for (int i = 0; i < matrix.rows; i++) {
        for (int j = 0; j < matrix.cols; j++)
            os <<(matrix.get(i, j) + 0.0) << " "; // the 0.0 just cleans up the zeros and no -0s weird stuff
        os << "\n";
    }
    return os;
}

/**
 * row1 := row1+row2
 * @param row1
 * @param row2
 */
template <Numeric T>
void Matrix<T>::addRow(int const row1, int const row2) {
    for (int i = 0; i < this->cols; i++) {
        set(this->get(row1, i) + this->get(row2, i),row1, i);
    }
}

/**
 * row1 := row1 + c*row2
 * @param row1 position of the first row
 * @param row2 position of the second row
 * @param scale just a number bro
 */
template <Numeric T>
void Matrix<T>::gaussianElimination(int const row1, int const row2, T scale) {
    T value;
    for (int i = 0; i < this->cols; i++) {
        value = this->get(row1, i) + scale*this->get(row2, i);
        tolerance(value);
        set(value,row1, i);
    }
}

template <Numeric T>
const int Matrix<T>::getRows() {
    return this->rows;
}
template <Numeric T>
const int Matrix<T>::getCols() {
    return this->cols;
}

template <Numeric T>
void Matrix<T>::transpose() {
    std::swap(this->rows, this->cols);
}

template <Numeric T>
void Matrix<T>::clear() {
    data.clear();
}
template <Numeric U>
bool operator==(Matrix<U> const& matrix, Matrix<U> const& matrix2) {
    if (matrix.rows != matrix2.rows || matrix.cols != matrix2.cols) {
        return false;
    }
        for (int i = 0; i < matrix.rows; i++) {
            for (int j = 0; j < matrix.cols; j++) {
                if (std::abs(matrix.get(i,j)-matrix.get(i,j)) > epsilon) {
                    return false;
                }
            }
        }
    return true;
}