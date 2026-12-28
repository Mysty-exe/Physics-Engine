#include <math/Vector2.h>

Vector2::Vector2()
{
    this->x = 0;
    this->y = 0;
}

Vector2::Vector2(double x)
{
    this->x = x;
    this->y = 0;
}

Vector2::Vector2(double x, double y)
{
    this->x = x;
    this->y = y;
}

double Vector2::getX() const
{
    return x;
}

double Vector2::getY() const
{
    return y;
}

void Vector2::setX(double x)
{
    this->x = x;
}

void Vector2::setY(double y)
{
    this->y = y;
}

void Vector2::setVector(double x, double y)
{
    this->x = x;
    this->y = y;
}

double Vector2::operator[](int index) const
{
    if (index < 0 || index > 1)
        throw std::out_of_range("Index out of bounds");

    if (index == 0)
        return x;
    else
        return y;
}

Vector2 Vector2::operator+(const Vector2 &rhs) const
{
    return Vector2(this->x + rhs.x, this->y + rhs.y);
}

Vector2 Vector2::operator-(const Vector2 &rhs) const
{
    return Vector2(this->x - rhs.x, this->y - rhs.y);
}

Vector2 Vector2::operator*(double scalar) const
{
    return Vector2(this->x * scalar, this->y * scalar);
}

Vector2 Vector2::operator/(double scalar) const
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    return Vector2(this->x / scalar, this->y / scalar);
}

Vector2 &Vector2::operator+=(const Vector2 &rhs)
{
    x += rhs.x;
    y += rhs.y;

    return *this;
}

Vector2 &Vector2::operator-=(const Vector2 &rhs)
{
    x -= rhs.x;
    y -= rhs.y;

    return *this;
}

Vector2 &Vector2::operator*=(double scalar)
{
    x *= scalar;
    y *= scalar;

    return *this;
}

Vector2 &Vector2::operator/=(double scalar)
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    x /= scalar;
    y /= scalar;

    return *this;
}

bool Vector2::operator==(const Vector2 &rhs) const
{
    if (x == rhs.x && y == rhs.y)
        return true;
    return false;
}

bool Vector2::operator!=(const Vector2 &rhs) const
{
    return !(*this == rhs);
}

double Vector2::dot(const Vector2 &rhs) const
{
    return this->x * rhs.x + this->y * rhs.y;
}

double Vector2::cross(const Vector2 &rhs) const
{
    return this->x * rhs.y - this->y * rhs.x;
}

double Vector2::getMagnitude() const
{
    return sqrt(getMagnitudeSqrd());
}

double Vector2::getMagnitudeSqrd() const
{
    return this->x * this->x + this->y * this->y;
}

void Vector2::normalize()
{
    double length = getMagnitude();

    if (length == 0)
        throw std::runtime_error("Division by zero error");

    *this /= length;
}

Vector2 Vector2::normalized() const
{
    double length = getMagnitude();

    if (length == 0)
        throw std::runtime_error("Division by zero error");

    return *this / length;
}

double Vector2::distanceFrom(const Vector2 &rhs) const
{
    return (*this - rhs).getMagnitude();
}

bool is_close(const Vector2 &lhs, const Vector2 &rhs, double epsilon)
{
    if ((abs(lhs.x - rhs.x) < epsilon) && (abs(lhs.y - rhs.y) < epsilon))
        return true;
    return false;
}

std::ostream &operator<<(std::ostream &os, const Vector2 &vec)
{
    os << "(" << vec.x << ", " << vec.y << ")";
    return os;
}
