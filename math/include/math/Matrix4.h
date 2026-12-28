#pragma once
#include <iostream>
#include <iomanip>
#include <math/Vector4.h>
#include <math/Matrix3.h>

class Matrix4
{
private:
    Vector4 colOne, colTwo, colThree, colFour;

public:
    Matrix4();
    Matrix4(Matrix3 rotation, Vector3 position);
    Matrix4(Vector4 colOne, Vector4 colTwo, Vector4 colThree, Vector4 colFour);
    static Matrix4 Identity();
    static Matrix4 Zero();

    Vector4 getColOne() const;
    Vector4 getColTwo() const;
    Vector4 getColThree() const;
    Vector4 getColFour() const;

    const Vector4 &operator[](int index) const;

    Matrix4 operator+(const Matrix4 &rhs) const;
    Matrix4 operator-(const Matrix4 &rhs) const;
    Matrix4 operator*(double scalar) const;
    Vector4 operator*(const Vector4 &rhs) const;
    Matrix4 operator*(const Matrix4 &rhs) const;
    Matrix4 operator/(double scalar) const;

    Matrix4 &operator+=(const Matrix4 &rhs);
    Matrix4 &operator-=(const Matrix4 &rhs);
    Matrix4 &operator*=(double scalar);
    Matrix4 &operator/=(double scalar);

    bool operator==(const Matrix4 &rhs) const;
    bool operator!=(const Matrix4 &rhs) const;

    double determinant() const;
    Matrix4 transpose() const;
    Matrix4 adjoint() const;
    Matrix4 cofactor() const;
    Matrix4 inverse() const;

    friend bool is_close(const Matrix4 &lhs, const Matrix4 &rhs, double epsilon = 1e-9);
    friend std::ostream &operator<<(std::ostream &os, const Matrix4 &mat);
};
