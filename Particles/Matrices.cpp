#include "Matrices.h"
#include <stdexcept>

namespace Matrices
{
Matrix::Matrix(int r, int c) : a(r, vector<double>(c, 0)), rows(r), cols(c) {}

Matrix operator+(const Matrix& x, const Matrix& y)
{
    if (x.getRows() != y.getRows() || x.getCols() != y.getCols())
        throw invalid_argument("Addition requires equal dimensions");
    Matrix result(x.getRows(), x.getCols());
    for (int i = 0; i < result.getRows(); ++i)
        for (int j = 0; j < result.getCols(); ++j)
            result(i,j) = x(i,j) + y(i,j);
    return result;
}

Matrix operator*(const Matrix& x, const Matrix& y)
{
    if (x.getCols() != y.getRows())
        throw invalid_argument("Inner dimensions must match");
    Matrix result(x.getRows(), y.getCols());
    for (int i = 0; i < result.getRows(); ++i)
        for (int j = 0; j < result.getCols(); ++j)
            for (int k = 0; k < x.getCols(); ++k)
                result(i,j) += x(i,k) * y(k,j);
    return result;
}

bool operator==(const Matrix& x, const Matrix& y)
{
    if (x.getRows() != y.getRows() || x.getCols() != y.getCols())
        return false;
    for (int i = 0; i < x.getRows(); ++i)
        for (int j = 0; j < x.getCols(); ++j)
            if (x(i,j) != y(i,j)) return false;
    return true;
}

bool operator!=(const Matrix& x, const Matrix& y) { return !(x == y); }

ostream& operator<<(ostream& os, const Matrix& x)
{
    for (int i = 0; i < x.getRows(); ++i)
    {
        if (i) os << '\n';
        for (int j = 0; j < x.getCols(); ++j)
        {
            if (j) os << ' ';
            os << x(i,j);
        }
    }
    return os;
}

RotationMatrix::RotationMatrix(double theta) : Matrix(2,2)
{
    a[0][0] = cos(theta);
    a[0][1] = -sin(theta);
    a[1][0] = sin(theta);
    a[1][1] = cos(theta);
}

ScalingMatrix::ScalingMatrix(double scale) : Matrix(2,2)
{
    a[0][0] = a[1][1] = scale;
}

TranslationMatrix::TranslationMatrix(double xShift, double yShift, int nCols)
    : Matrix(2,nCols)
{
    for (int j = 0; j < nCols; ++j)
    {
        a[0][j] = xShift;
        a[1][j] = yShift;
    }
}
}
