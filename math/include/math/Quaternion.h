#pragma once
#include <iostream>
#include <math/Matrix3.h>

class Quaternion
{
private:
    double a, b, c, d;

public:
    Quaternion();
    Quaternion(double scalar, Vector3 vector);
    Quaternion(double a, double b, double c, double d);
    static Quaternion fromAxisAngle(Vector3 axis, double angle);
    static Quaternion Identity();
    static Quaternion Zero();

    Vector3 getVector() const;

    Quaternion operator+(const Quaternion &rhs) const;
    Quaternion operator-(const Quaternion &rhs) const;
    Quaternion operator*(const Quaternion &rhs) const;
    Quaternion operator*(double scalar) const;
    Quaternion operator/(double scalar) const;

    Quaternion &operator+=(const Quaternion &rhs);
    Quaternion &operator-=(const Quaternion &rhs);
    Quaternion &operator*=(const Quaternion &rhs);
    Quaternion &operator*=(double scalar);
    Quaternion &operator/=(double scalar);
    bool operator==(const Quaternion &rhs) const;
    bool operator!=(const Quaternion &rhs) const;

    double getMagnitude() const;
    double getMagnitudeSqrd() const;
    Quaternion conjugate() const;
    Quaternion inverse() const;
    Quaternion normalized() const;
    void normalize();

    void rotate(Vector3 &vector) const;
    Vector3 rotated(const Vector3 vector) const;
    Matrix3 toMatrix() const;

    friend bool is_close(const Quaternion &lhs, const Quaternion &rhs, double epsilon = 1e-9);
    friend std::ostream &operator<<(std::ostream &os, const Quaternion &rhs);
};