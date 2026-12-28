#pragma once
#include <iostream>
#include <cmath>

class Vector2
{
private:
    double x, y;

public:
    Vector2();
    explicit Vector2(double x);
    Vector2(double x, double y);

    double getX() const;
    double getY() const;

    void setX(double x);
    void setY(double y);
    void setVector(double x, double y);
    double operator[](int index) const;

    Vector2 operator+(const Vector2 &rhs) const;
    Vector2 operator-(const Vector2 &rhs) const;
    Vector2 operator*(double scalar) const;
    Vector2 operator/(double scalar) const;

    Vector2 &operator+=(const Vector2 &rhs);
    Vector2 &operator-=(const Vector2 &rhs);
    Vector2 &operator*=(double scalar);
    Vector2 &operator/=(double scalar);
    bool operator==(const Vector2 &rhs) const;
    bool operator!=(const Vector2 &rhs) const;

    double dot(const Vector2 &rhs) const;
    double cross(const Vector2 &rhs) const;

    double getMagnitude() const;
    double getMagnitudeSqrd() const;
    void normalize();
    Vector2 normalized() const;
    double distanceFrom(const Vector2 &rhs) const;

    friend bool is_close(const Vector2 &lhs, const Vector2 &rhs, double epsilon = 1e-9);
    friend std::ostream &operator<<(std::ostream &os, const Vector2 &rhs);
};
