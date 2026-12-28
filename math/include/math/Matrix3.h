#pragma once
#include <iostream>
#include <iomanip>
#include <math/Vector3.h>

class Matrix3
{
private:
    Vector3 colOne, colTwo, colThree;

public:
    Matrix3();
    Matrix3(Vector3 colOne, Vector3 colTwo, Vector3 colThree);
    static Matrix3 Identity();
    static Matrix3 Zero();

    Vector3 getColOne() const;
    Vector3 getColTwo() const;
    Vector3 getColThree() const;

    const Vector3 &operator[](int index) const;

    Matrix3 operator+(const Matrix3 &rhs) const;
    Matrix3 operator-(const Matrix3 &rhs) const;
    Matrix3 operator*(double scalar) const;
    Vector3 operator*(const Vector3 &rhs) const;
    Matrix3 operator*(const Matrix3 &rhs) const;
    Matrix3 operator/(double scalar) const;

    Matrix3 &operator+=(const Matrix3 &rhs);
    Matrix3 &operator-=(const Matrix3 &rhs);
    Matrix3 &operator*=(double scalar);
    Matrix3 &operator/=(double scalar);

    bool operator==(const Matrix3 &rhs) const;
    bool operator!=(const Matrix3 &rhs) const;

    double determinant() const;
    Matrix3 transpose() const;
    Matrix3 adjoint() const;
    Matrix3 cofactor() const;
    Matrix3 inverse() const;

    friend bool is_close(const Matrix3 &lhs, const Matrix3 &rhs, double epsilon = 1e-9);
    friend std::ostream &operator<<(std::ostream &os, const Matrix3 &mat);
};
