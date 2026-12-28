#pragma once
#include <iostream>
#include <cmath>
#include <math/Vector3.h>

class Vector4
{
private:
    double x, y, z, w;

public:
    Vector4();
    Vector4(double x, double y, double z, double w);
    Vector4(Vector3 vector, double w);

    double getX() const;
    double getY() const;
    double getZ() const;
    double getW() const;

    void setX(double x);
    void setY(double y);
    void setZ(double y);
    void setW(double y);
    void setVector(double x, double y, double z, double w);

    double operator[](int index) const;
    Vector4 operator+(const Vector4 &rhs) const;
    Vector4 operator-(const Vector4 &rhs) const;
    Vector4 operator*(double scalar) const;
    Vector4 operator/(double scalar) const;

    Vector4 &operator+=(const Vector4 &rhs);
    Vector4 &operator-=(const Vector4 &rhs);
    Vector4 &operator*=(double scalar);
    Vector4 &operator/=(double scalar);
    bool operator==(const Vector4 &rhs) const;
    bool operator!=(const Vector4 &rhs) const;

    double getMagnitude() const;
    double getMagnitudeSqrd() const;
    void normalize();
    Vector4 normalized() const;
    double distanceFrom(const Vector4 &rhs) const;

    friend bool is_close(const Vector4 &lhs, const Vector4 &rhs, double epsilon = 1e-9);
    friend std::ostream &operator<<(std::ostream &os, const Vector4 &rhs);
};
