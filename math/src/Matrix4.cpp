#include <math/Matrix4.h>

Matrix4::Matrix4()
{
    *this = Matrix4::Identity();
}

Matrix4::Matrix4(Matrix3 rotation, Vector3 position)
{
    this->colOne = Vector4(rotation.getColOne(), 0);
    this->colTwo = Vector4(rotation.getColTwo(), 0);
    this->colThree = Vector4(rotation.getColThree(), 0);
    this->colFour = Vector4(position, 1);
}

Matrix4::Matrix4(Vector4 colOne, Vector4 colTwo, Vector4 colThree, Vector4 colFour)
{
    this->colOne = colOne;
    this->colTwo = colTwo;
    this->colThree = colThree;
    this->colFour = colFour;
}

Matrix4 Matrix4::Identity()
{
    return Matrix4(Vector4(1, 0, 0, 0), Vector4(0, 1, 0, 0), Vector4(0, 0, 1, 0), Vector4(0, 0, 0, 1));
}

Matrix4 Matrix4::Zero()
{
    return Matrix4(Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0), Vector4(0, 0, 0, 0));
}

Vector4 Matrix4::getColOne() const
{
    return colOne;
}

Vector4 Matrix4::getColTwo() const
{
    return colTwo;
}

Vector4 Matrix4::getColThree() const
{
    return colThree;
}

Vector4 Matrix4::getColFour() const
{
    return colFour;
}

const Vector4 &Matrix4::operator[](int index) const
{
    if (index < 0 || index > 3)
        throw std::out_of_range("Index out of bounds");

    if (index == 0)
        return colOne;
    else if (index == 1)
        return colTwo;
    else if (index == 2)
        return colThree;
    else
        return colFour;
}

Matrix4 Matrix4::operator+(const Matrix4 &rhs) const
{
    return Matrix4(colOne + rhs.getColOne(), colTwo + rhs.getColTwo(), colThree + rhs.getColThree(), colFour + rhs.getColFour());
}

Matrix4 Matrix4::operator-(const Matrix4 &rhs) const
{
    return Matrix4(colOne - rhs.getColOne(), colTwo - rhs.getColTwo(), colThree - rhs.getColThree(), colFour - rhs.getColFour());
}

Matrix4 Matrix4::operator*(double scalar) const
{
    return Matrix4(colOne * scalar, colTwo * scalar, colThree * scalar, colFour * scalar);
}

Vector4 Matrix4::operator*(const Vector4 &rhs) const
{
    return Vector4(
        colOne.getX() * rhs.getX() + colTwo.getX() * rhs.getY() + colThree.getX() * rhs.getZ() + colFour.getX() * rhs.getW(),
        colOne.getY() * rhs.getX() + colTwo.getY() * rhs.getY() + colThree.getY() * rhs.getZ() + colFour.getY() * rhs.getW(),
        colOne.getZ() * rhs.getX() + colTwo.getZ() * rhs.getY() + colThree.getZ() * rhs.getZ() + colFour.getZ() * rhs.getW(),
        colOne.getW() * rhs.getX() + colTwo.getW() * rhs.getY() + colThree.getW() * rhs.getZ() + colFour.getW() * rhs.getW());
}

Matrix4 Matrix4::operator*(const Matrix4 &rhs) const
{
    return Matrix4(
        Vector4(
            (*this)[0][0] * rhs[0][0] + (*this)[1][0] * rhs[0][1] + (*this)[2][0] * rhs[0][2] + (*this)[3][0] * rhs[0][3],
            (*this)[0][1] * rhs[0][0] + (*this)[1][1] * rhs[0][1] + (*this)[2][1] * rhs[0][2] + (*this)[3][1] * rhs[0][3],
            (*this)[0][2] * rhs[0][0] + (*this)[1][2] * rhs[0][1] + (*this)[2][2] * rhs[0][2] + (*this)[3][2] * rhs[0][3],
            (*this)[0][3] * rhs[0][0] + (*this)[1][3] * rhs[0][1] + (*this)[2][3] * rhs[0][2] + (*this)[3][3] * rhs[0][3]),
        Vector4(
            (*this)[0][0] * rhs[1][0] + (*this)[1][0] * rhs[1][1] + (*this)[2][0] * rhs[1][2] + (*this)[3][0] * rhs[1][3],
            (*this)[0][1] * rhs[1][0] + (*this)[1][1] * rhs[1][1] + (*this)[2][1] * rhs[1][2] + (*this)[3][1] * rhs[1][3],
            (*this)[0][2] * rhs[1][0] + (*this)[1][2] * rhs[1][1] + (*this)[2][2] * rhs[1][2] + (*this)[3][2] * rhs[1][3],
            (*this)[0][3] * rhs[1][0] + (*this)[1][3] * rhs[1][1] + (*this)[2][3] * rhs[1][2] + (*this)[3][3] * rhs[1][3]),
        Vector4(
            (*this)[0][0] * rhs[2][0] + (*this)[1][0] * rhs[2][1] + (*this)[2][0] * rhs[2][2] + (*this)[3][0] * rhs[2][3],
            (*this)[0][1] * rhs[2][0] + (*this)[1][1] * rhs[2][1] + (*this)[2][1] * rhs[2][2] + (*this)[3][1] * rhs[2][3],
            (*this)[0][2] * rhs[2][0] + (*this)[1][2] * rhs[2][1] + (*this)[2][2] * rhs[2][2] + (*this)[3][2] * rhs[2][3],
            (*this)[0][3] * rhs[2][0] + (*this)[1][3] * rhs[2][1] + (*this)[2][3] * rhs[2][2] + (*this)[3][3] * rhs[2][3]),
        Vector4(
            (*this)[0][0] * rhs[3][0] + (*this)[1][0] * rhs[3][1] + (*this)[2][0] * rhs[3][2] + (*this)[3][0] * rhs[3][3],
            (*this)[0][1] * rhs[3][0] + (*this)[1][1] * rhs[3][1] + (*this)[2][1] * rhs[3][2] + (*this)[3][1] * rhs[3][3],
            (*this)[0][2] * rhs[3][0] + (*this)[1][2] * rhs[3][1] + (*this)[2][2] * rhs[3][2] + (*this)[3][2] * rhs[3][3],
            (*this)[0][3] * rhs[3][0] + (*this)[1][3] * rhs[3][1] + (*this)[2][3] * rhs[3][2] + (*this)[3][3] * rhs[3][3]));
}

Matrix4 Matrix4::operator/(double scalar) const
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    return Matrix4(colOne / scalar, colTwo / scalar, colThree / scalar, colFour / scalar);
}

Matrix4 &Matrix4::operator+=(const Matrix4 &rhs)
{
    colOne += rhs.getColOne();
    colTwo += rhs.getColTwo();
    colThree += rhs.getColThree();
    colFour += rhs.getColFour();
    return *this;
}

Matrix4 &Matrix4::operator-=(const Matrix4 &rhs)
{
    colOne -= rhs.getColOne();
    colTwo -= rhs.getColTwo();
    colThree -= rhs.getColThree();
    colFour -= rhs.getColFour();
    return *this;
}

Matrix4 &Matrix4::operator*=(double scalar)
{
    colOne *= scalar;
    colTwo *= scalar;
    colThree *= scalar;
    colFour *= scalar;
    return *this;
}

Matrix4 &Matrix4::operator/=(double scalar)
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    colOne /= scalar;
    colTwo /= scalar;
    colThree /= scalar;
    colFour /= scalar;
    return *this;
}

bool Matrix4::operator==(const Matrix4 &rhs) const
{
    return (colOne == rhs.getColOne() && colTwo == rhs.getColTwo() && colThree == rhs.getColThree() && colFour == rhs.getColFour());
}

bool Matrix4::operator!=(const Matrix4 &rhs) const
{
    return !(*this == rhs);
}

double Matrix4::determinant() const
{
    double det1 = Matrix3(Vector3(colTwo[1], colTwo[2], colTwo[3]), Vector3(colThree[1], colThree[2], colThree[3]), Vector3(colFour[1], colFour[2], colFour[3])).determinant();
    double det2 = Matrix3(Vector3(colOne[1], colOne[2], colOne[3]), Vector3(colThree[1], colThree[2], colThree[3]), Vector3(colFour[1], colFour[2], colFour[3])).determinant();
    double det3 = Matrix3(Vector3(colOne[1], colOne[2], colOne[3]), Vector3(colTwo[1], colTwo[2], colTwo[3]), Vector3(colFour[1], colFour[2], colFour[3])).determinant();
    double det4 = Matrix3(Vector3(colOne[1], colOne[2], colOne[3]), Vector3(colTwo[1], colTwo[2], colTwo[3]), Vector3(colThree[1], colThree[2], colThree[3])).determinant();
    return colOne[0] * det1 - colTwo[0] * det2 + colThree[0] * det3 - colFour[0] * det4;
}

Matrix4 Matrix4::transpose() const
{
    Vector4 newColOne = Vector4(colOne[0], colTwo[0], colThree[0], colFour[0]);
    Vector4 newColTwo = Vector4(colOne[1], colTwo[1], colThree[1], colFour[1]);
    Vector4 newColThree = Vector4(colOne[2], colTwo[2], colThree[2], colFour[2]);
    Vector4 newColFour = Vector4(colOne[3], colTwo[3], colThree[3], colFour[3]);
    return Matrix4(newColOne, newColTwo, newColThree, newColFour);
}

Matrix4 Matrix4::adjoint() const
{
    return cofactor().transpose();
}

Matrix4 Matrix4::cofactor() const
{
    return Matrix4(
        Vector4(
            Matrix3(Vector3(colTwo[1], colTwo[2], colTwo[3]), Vector3(colThree[1], colThree[2], colThree[3]), Vector3(colFour[1], colFour[2], colFour[3])).determinant(),
            Matrix3(Vector3(colTwo[0], colTwo[2], colTwo[3]), Vector3(colThree[0], colThree[2], colThree[3]), Vector3(colFour[0], colFour[2], colFour[3])).determinant() * -1,
            Matrix3(Vector3(colTwo[0], colTwo[1], colTwo[3]), Vector3(colThree[0], colThree[1], colThree[3]), Vector3(colFour[0], colFour[1], colFour[3])).determinant(),
            Matrix3(Vector3(colTwo[0], colTwo[1], colTwo[2]), Vector3(colThree[0], colThree[1], colThree[2]), Vector3(colFour[0], colFour[1], colFour[2])).determinant() * -1),

        Vector4(
            Matrix3(Vector3(colOne[1], colOne[2], colOne[3]), Vector3(colThree[1], colThree[2], colThree[3]), Vector3(colFour[1], colFour[2], colFour[3])).determinant() * -1,
            Matrix3(Vector3(colOne[0], colOne[2], colOne[3]), Vector3(colThree[0], colThree[2], colThree[3]), Vector3(colFour[0], colFour[2], colFour[3])).determinant(),
            Matrix3(Vector3(colOne[0], colOne[1], colOne[3]), Vector3(colThree[0], colThree[1], colThree[3]), Vector3(colFour[0], colFour[1], colFour[3])).determinant() * -1,
            Matrix3(Vector3(colOne[0], colOne[1], colOne[2]), Vector3(colThree[0], colThree[1], colThree[2]), Vector3(colFour[0], colFour[1], colFour[2])).determinant()),

        Vector4(
            Matrix3(Vector3(colOne[1], colOne[2], colOne[3]), Vector3(colTwo[1], colTwo[2], colTwo[3]), Vector3(colFour[1], colFour[2], colFour[3])).determinant(),
            Matrix3(Vector3(colOne[0], colOne[2], colOne[3]), Vector3(colTwo[0], colTwo[2], colTwo[3]), Vector3(colFour[0], colFour[2], colFour[3])).determinant() * -1,
            Matrix3(Vector3(colOne[0], colOne[1], colOne[3]), Vector3(colTwo[0], colTwo[1], colTwo[3]), Vector3(colFour[0], colFour[1], colFour[3])).determinant(),
            Matrix3(Vector3(colOne[0], colOne[1], colOne[2]), Vector3(colTwo[0], colTwo[1], colTwo[2]), Vector3(colFour[0], colFour[1], colFour[2])).determinant() * -1),
        Vector4(
            Matrix3(Vector3(colOne[1], colOne[2], colOne[3]), Vector3(colTwo[1], colTwo[2], colTwo[3]), Vector3(colThree[1], colThree[2], colThree[3])).determinant() * -1,
            Matrix3(Vector3(colOne[0], colOne[2], colOne[3]), Vector3(colTwo[0], colTwo[2], colTwo[3]), Vector3(colThree[0], colThree[2], colThree[3])).determinant(),
            Matrix3(Vector3(colOne[0], colOne[1], colOne[3]), Vector3(colTwo[0], colTwo[1], colTwo[3]), Vector3(colThree[0], colThree[1], colThree[3])).determinant() * -1,
            Matrix3(Vector3(colOne[0], colOne[1], colOne[2]), Vector3(colTwo[0], colTwo[1], colTwo[2]), Vector3(colThree[0], colThree[1], colThree[2])).determinant()));
}

Matrix4 Matrix4::inverse() const
{
    double d = determinant();
    if (d == 0)
        throw std::runtime_error("Determinant is Zero");

    return adjoint() / d;
}

bool is_close(const Matrix4 &lhs, const Matrix4 &rhs, double epsilon)
{
    return (is_close(lhs.getColOne(), rhs.getColOne(), epsilon) &&
            is_close(lhs.getColTwo(), rhs.getColTwo(), epsilon) &&
            is_close(lhs.getColThree(), rhs.getColThree(), epsilon) &&
            is_close(lhs.getColFour(), rhs.getColFour(), epsilon));
}

std::ostream &operator<<(std::ostream &os, const Matrix4 &mat)
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            os << std::setw(9) << std::fixed << std::setprecision(5) << mat[j][i] << " ";
        }
        os << std::endl;
    }
    return os;
}