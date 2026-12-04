//
// Created by Adami on 9/11/2026.
//
// The following will be applicable for matrix of type real numbers so doubles, mpz_class etc...

#include "Matrix.h"
#include "MatrixOPS.h"
#include <random>
#include <gmpxx.h>

namespace MatrixOPS {
    template <Numeric T>
    Matrix<T> static identityMatrix(const int n) {
        std::vector<T> data;
        data.reserve(n * n);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                data.push_back(i == j ? static_cast<T>(1) : static_cast<T>(0));
            }
        }
        return Matrix<T>(data, n, n);
    }

    template <Numeric T>
    void static identityMatrix(Matrix<T> &m) {

        for (int i = 0; i < m.getRows(); ++i) {

        }
    }

    /**
     * This just gets the biggest numbers that can be pivots and organizes it along the diagonal
     * @tparam T T is a generic Numeric Type meaning T has to support +,-,*,/ and be able to be passed through elementary functions
     * @param m Matrix
     */
    template <Numeric T>
    void static pivotizeMatrix(Matrix<T> &m) {
        int const range { std::min(m.getCols(), m.getRows()) };
        for (int col  = 0; col < range; col++) {
            T max = m.get(col, col);
            for (int row = col; row < m.getRows(); row++) {
                if (max < m.get(row, col)) {
                    max = m.get(row,col);
                    m.switchRows(col,row);
                }
            }
        }
    }

    template <Numeric T>
    void static randomizeMatrixINT(Matrix<T> &m, int low, int high) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<T> dis(low, high);

        for (int i = 0; i < m.getRows(); i++) {
            for (int j = 0; j < m.getCols(); j++) {
                m.set(dis(gen),i,j);
            }
        }
    }

    template <Numeric T>
    void randomizeMatrixDOUBLE(Matrix<T> &m, double low, double high) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<T> dis(low, high);

        for (int i = 0; i < m.getRows(); i++) {
            for (int j = 0; j < m.getCols(); j++) {
                m.set(dis(gen),i,j);
            }
        }
    }

    // practically idc about making the bounds gmp ints as it's kind of a waste of memory instead of just doubles
    template <Numeric T>
    void randomizeMatrixGMPXX(Matrix<T> &m,double low, double high) {
        mpz_class span = high - low + 1;
        gmp_randclass rng(gmp_randinit_mt);
        std::random_device rd;
        rng.seed(rd());
        for (int i = 0; i < m.getRows(); i++) {
            for (int j = 0; j < m.getCols(); j++) {
                m.set(low+rng.get_z_range(span),i,j);
            }
        }
    }

    // TODO: Ints do not work for this
    // Maybe as a feature I can cast the matrix as a double matrix but I don't know
    /**
     * reduced row echelon form
     * @tparam T Type of numeric
     * @param m Matrix
     */
    template <Numeric T>
        void static rref(Matrix<T> &m, bool debug) {

        pivotizeMatrix(m);
        for (int i = 0; i < m.getCols(); i++) {
            for (int j = i+1 ; j < m.getRows(); j++) {
                // gets it's pivot and eliminates it to get zero prob should check for zeros :/
                m.gaussianElimination(j,i,-1*m.get(j,i)/m.get(i,i));
                if (debug) {
                    std::cout << m << "\n\n";
                }
            }
        }
        // some kind of like pivotize thing
        // I think the amount of zeros should atleast indicate what row it's on eg 0 0's is like row 1 and 1 0 is row 2 etc...
        int zeros {0};
        int freevar {0};
        for (int i = 0; i < m.getRows(); i++) {
            for (int j = 0; j < m.getCols(); j++) {
                if (m.get(i,j) == 0) {
                    zeros++;
                }
            }
            if (zeros == m.getCols()) { // if you get a free variable this should go at the bottom conventionally
                m.switchRows(i,m.getRows()-freevar);
                freevar++;
            } else {
                m.switchRows(i,zeros);
            }
            if (debug) {
                std::cout << m << "\n\n";
            }
            zeros = 0;
        }
        zeros = std::min(m.getRows()-1,m.getCols()-1);
        for (int i = zeros-freevar; i > 0; i--) {
            if (m.get(i,i) != 0) {
                for (int j = i-1; j >= 0; j--) {
                    // j-th row := j-th row - i-th row * pivot to eliminate
                    m.gaussianElimination(j,i,-1*m.get(j,i)/m.get(i,i));
                    if (debug) {
                        std::cout << m << "\n\n";
                    }
                }
            }
        }

        for (int i = 0; i < m.getRows()-freevar; i++) {
            m.scalingRow(i,1/m.get(i,i)); // 1/pivot = 0 some tom foolery
            if (debug) {
                std::cout << m << "\n\n";
            }
        }
    }
    template <Numeric T>
    void static rref(Matrix<T> &m) {
        rref(m,false);
    }
}
