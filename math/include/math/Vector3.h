#pragma once
#include <iostream>
#include <cmath>

class Vector3
{
private:
    double x, y, z;

public:
    Vector3();
    explicit Vector3(double x);
    Vector3(double x, double y);
    Vector3(double x, double y, double z);

    double getX() const;
    double getY() const;
    double getZ() const;

    void setX(double x);
    void setY(double y);
    void setZ(double y);
    void setVector(double x, double y, double z);

    double operator[](int index) const;
    Vector3 operator+(const Vector3 &rhs) const;
    Vector3 operator-(const Vector3 &rhs) const;
    Vector3 operator*(double scalar) const;
    Vector3 operator/(double scalar) const;

    Vector3 &operator+=(const Vector3 &rhs);
    Vector3 &operator-=(const Vector3 &rhs);
    Vector3 &operator*=(double scalar);
    Vector3 &operator/=(double scalar);
    bool operator==(const Vector3 &rhs) const;
    bool operator!=(const Vector3 &rhs) const;

    double dot(const Vector3 &rhs) const;
    Vector3 cross(const Vector3 &rhs) const;

    double getMagnitude() const;
    double getMagnitudeSqrd() const;
    void normalize();
    Vector3 normalized() const;
    double distanceFrom(const Vector3 &rhs) const;

    friend bool is_close(const Vector3 &lhs, const Vector3 &rhs, double epsilon = 1e-9);
    friend std::ostream &operator<<(std::ostream &os, const Vector3 &rhs);
};
