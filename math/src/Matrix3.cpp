#include <math/Matrix3.h>

Matrix3::Matrix3()
{
    *this = Matrix3::Identity();
}

Matrix3::Matrix3(Vector3 colOne, Vector3 colTwo, Vector3 colThree)
{
    this->colOne = colOne;
    this->colTwo = colTwo;
    this->colThree = colThree;
}

Matrix3 Matrix3::Identity()
{
    return Matrix3(Vector3(1, 0, 0), Vector3(0, 1, 0), Vector3(0, 0, 1));
}

Matrix3 Matrix3::Zero()
{
    return Matrix3(Vector3(0, 0, 0), Vector3(0, 0, 0), Vector3(0, 0, 0));
}

Vector3 Matrix3::getColOne() const
{
    return colOne;
}

Vector3 Matrix3::getColTwo() const
{
    return colTwo;
}

Vector3 Matrix3::getColThree() const
{
    return colThree;
}

const Vector3 &Matrix3::operator[](int index) const
{
    if (index < 0 || index > 2)
        throw std::out_of_range("Index out of bounds");

    if (index == 0)
        return colOne;
    else if (index == 1)
        return colTwo;
    else
        return colThree;
}

Matrix3 Matrix3::operator+(const Matrix3 &rhs) const
{
    return Matrix3(colOne + rhs.getColOne(), colTwo + rhs.getColTwo(), colThree + rhs.getColThree());
}

Matrix3 Matrix3::operator-(const Matrix3 &rhs) const
{
    return Matrix3(colOne - rhs.getColOne(), colTwo - rhs.getColTwo(), colThree - rhs.getColThree());
}

Matrix3 Matrix3::operator*(double scalar) const
{
    return Matrix3(colOne * scalar, colTwo * scalar, colThree * scalar);
}

Vector3 Matrix3::operator*(const Vector3 &rhs) const
{
    return Vector3(
        colOne.getX() * rhs.getX() + colTwo.getX() * rhs.getY() + colThree.getX() * rhs.getZ(),
        colOne.getY() * rhs.getX() + colTwo.getY() * rhs.getY() + colThree.getY() * rhs.getZ(),
        colOne.getZ() * rhs.getX() + colTwo.getZ() * rhs.getY() + colThree.getZ() * rhs.getZ());
}

Matrix3 Matrix3::operator*(const Matrix3 &rhs) const
{
    return Matrix3(
        Vector3(
            (*this)[0][0] * rhs[0][0] + (*this)[1][0] * rhs[0][1] + (*this)[2][0] * rhs[0][2],
            (*this)[0][1] * rhs[0][0] + (*this)[1][1] * rhs[0][1] + (*this)[2][1] * rhs[0][2],
            (*this)[0][2] * rhs[0][0] + (*this)[1][2] * rhs[0][1] + (*this)[2][2] * rhs[0][2]),
        Vector3(
            (*this)[0][0] * rhs[1][0] + (*this)[1][0] * rhs[1][1] + (*this)[2][0] * rhs[1][2],
            (*this)[0][1] * rhs[1][0] + (*this)[1][1] * rhs[1][1] + (*this)[2][1] * rhs[1][2],
            (*this)[0][2] * rhs[1][0] + (*this)[1][2] * rhs[1][1] + (*this)[2][2] * rhs[1][2]),
        Vector3(
            (*this)[0][0] * rhs[2][0] + (*this)[1][0] * rhs[2][1] + (*this)[2][0] * rhs[2][2],
            (*this)[0][1] * rhs[2][0] + (*this)[1][1] * rhs[2][1] + (*this)[2][1] * rhs[2][2],
            (*this)[0][2] * rhs[2][0] + (*this)[1][2] * rhs[2][1] + (*this)[2][2] * rhs[2][2]));
}

Matrix3 Matrix3::operator/(double scalar) const
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    return Matrix3(colOne / scalar, colTwo / scalar, colThree / scalar);
}

Matrix3 &Matrix3::operator+=(const Matrix3 &rhs)
{
    colOne += rhs.getColOne();
    colTwo += rhs.getColTwo();
    colThree += rhs.getColThree();
    return *this;
}

Matrix3 &Matrix3::operator-=(const Matrix3 &rhs)
{
    colOne -= rhs.getColOne();
    colTwo -= rhs.getColTwo();
    colThree -= rhs.getColThree();
    return *this;
}

Matrix3 &Matrix3::operator*=(double scalar)
{
    colOne *= scalar;
    colTwo *= scalar;
    colThree *= scalar;
    return *this;
}

Matrix3 &Matrix3::operator/=(double scalar)
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    colOne /= scalar;
    colTwo /= scalar;
    colThree /= scalar;
    return *this;
}

bool Matrix3::operator==(const Matrix3 &rhs) const
{
    return (colOne == rhs.getColOne() && colTwo == rhs.getColTwo() && colThree == rhs.getColThree());
}

bool Matrix3::operator!=(const Matrix3 &rhs) const
{
    return !(*this == rhs);
}

double Matrix3::determinant() const
{
    return (
        (colOne[0] * (colTwo[1] * colThree[2] - colThree[1] * colTwo[2])) -
        (colTwo[0] * (colOne[1] * colThree[2] - colThree[1] * colOne[2])) +
        (colThree[0] * (colOne[1] * colTwo[2] - colTwo[1] * colOne[2])));
}

Matrix3 Matrix3::transpose() const
{
    Vector3 newColOne = Vector3(colOne[0], colTwo[0], colThree[0]);
    Vector3 newColTwo = Vector3(colOne[1], colTwo[1], colThree[1]);
    Vector3 newColThree = Vector3(colOne[2], colTwo[2], colThree[2]);
    return Matrix3(newColOne, newColTwo, newColThree);
}

Matrix3 Matrix3::adjoint() const
{
    return Matrix3(
        Vector3(
            (*this)[1][1] * (*this)[2][2] - (*this)[2][1] * (*this)[1][2],
            ((*this)[0][1] * (*this)[2][2] - (*this)[2][1] * (*this)[0][2]) * -1,
            (*this)[0][1] * (*this)[1][2] - (*this)[1][1] * (*this)[0][2]),
        Vector3(
            ((*this)[1][0] * (*this)[2][2] - (*this)[2][0] * (*this)[1][2]) * -1,
            (*this)[0][0] * (*this)[2][2] - (*this)[2][0] * (*this)[0][2],
            ((*this)[0][0] * (*this)[1][2] - (*this)[1][0] * (*this)[0][2]) * -1),
        Vector3(
            (*this)[1][0] * (*this)[2][1] - (*this)[2][0] * (*this)[1][1],
            ((*this)[0][0] * (*this)[2][1] - (*this)[2][0] * (*this)[0][1]) * -1,
            (*this)[0][0] * (*this)[1][1] - (*this)[1][0] * (*this)[0][1]));
}

Matrix3 Matrix3::cofactor() const
{
    return adjoint().transpose();
}

Matrix3 Matrix3::inverse() const
{
    double d = determinant();
    if (d == 0)
        throw std::runtime_error("Determinant is Zero");

    return adjoint() / d;
}

bool is_close(const Matrix3 &lhs, const Matrix3 &rhs, double epsilon)
{
    return (is_close(lhs.getColOne(), rhs.getColOne(), epsilon) &&
            is_close(lhs.getColTwo(), rhs.getColTwo(), epsilon) &&
            is_close(lhs.getColThree(), rhs.getColThree(), epsilon));
}

std::ostream &operator<<(std::ostream &os, const Matrix3 &mat)
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            os << std::setw(9) << std::fixed << std::setprecision(5) << mat[j][i] << " ";
        }
        os << std::endl;
    }
    return os;
}