#include <iostream>
#include <gmpxx.h>
#include "src/MDMath/MatrixOPS.h"
#include <vector>

int main() {
    int const row {10};
    int const col {11};
    const std::vector<mpz_class> a(row*col, 0.0);

    Matrix A(a, row,col);
    MatrixOPS::randomizeMatrixGMPXX(A, 0,10);
    std::cout << A << "\n" << "\n";
    MatrixOPS::rref(A);
    std::cout << A;
    return 0;
};
