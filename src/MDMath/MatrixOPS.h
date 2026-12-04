//
// Created by Adami on 9/11/2026.
//
// dead file ○( ＾皿＾)っ Hehehe…
#pragma once
#include "Matrix.h"
namespace MatrixOPS {
    template  <Numeric T>
    Matrix<T> static identityMatrix(const int n);


    template  <Numeric T>
    void static rref(Matrix<T> &m);
}


#include "MatrixOPS.cpp"