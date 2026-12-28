#include <math/Vector3.h>

Vector3::Vector3()
{
    this->x = 0;
    this->y = 0;
    this->z = 0;
}

Vector3::Vector3(double x)
{
    this->x = x;
    this->y = 0;
    this->z = 0;
}

Vector3::Vector3(double x, double y)
{
    this->x = x;
    this->y = y;
    this->z = 0;
}

Vector3::Vector3(double x, double y, double z)
{
    this->x = x;
    this->y = y;
    this->z = z;
}

double Vector3::getX() const
{
    return x;
}

double Vector3::getY() const
{
    return y;
}

double Vector3::getZ() const
{
    return z;
}

void Vector3::setX(double x)
{
    this->x = x;
}

void Vector3::setY(double y)
{
    this->y = y;
}

void Vector3::setZ(double z)
{
    this->z = z;
}

void Vector3::setVector(double x, double y, double z)
{
    this->x = x;
    this->y = y;
    this->z = z;
}

double Vector3::operator[](int index) const
{
    if (index < 0 || index > 2)
        throw std::out_of_range("Index out of bounds");

    if (index == 0)
        return x;
    else if (index == 1)
        return y;
    else
        return z;
}

Vector3 Vector3::operator+(const Vector3 &rhs) const
{
    return Vector3(this->x + rhs.x, this->y + rhs.y, this->z + rhs.z);
}

Vector3 Vector3::operator-(const Vector3 &rhs) const
{
    return Vector3(this->x - rhs.x, this->y - rhs.y, this->z - rhs.z);
}

Vector3 Vector3::operator*(double scalar) const
{
    return Vector3(this->x * scalar, this->y * scalar, this->z * scalar);
}

Vector3 Vector3::operator/(double scalar) const
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    return Vector3(this->x / scalar, this->y / scalar, this->z / scalar);
}

Vector3 &Vector3::operator+=(const Vector3 &rhs)
{
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;

    return *this;
}

Vector3 &Vector3::operator-=(const Vector3 &rhs)
{
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;

    return *this;
}

Vector3 &Vector3::operator*=(double scalar)
{
    x *= scalar;
    y *= scalar;
    z *= scalar;

    return *this;
}

Vector3 &Vector3::operator/=(double scalar)
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    x /= scalar;
    y /= scalar;
    z /= scalar;

    return *this;
}

bool Vector3::operator==(const Vector3 &rhs) const
{
    if (x == rhs.x && y == rhs.y && z == rhs.z)
        return true;
    return false;
}

bool Vector3::operator!=(const Vector3 &rhs) const
{
    return !(*this == rhs);
}

double Vector3::dot(const Vector3 &rhs) const
{
    return this->x * rhs.x + this->y * rhs.y + this->z * rhs.z;
}

Vector3 Vector3::cross(const Vector3 &rhs) const
{
    return Vector3(this->y * rhs.z - this->z * rhs.y, this->z * rhs.x - this->x * rhs.z, this->x * rhs.y - this->y * rhs.x);
}

double Vector3::getMagnitude() const
{
    return sqrt(getMagnitudeSqrd());
}

double Vector3::getMagnitudeSqrd() const
{
    return this->x * this->x + this->y * this->y + this->z * this->z;
}

void Vector3::normalize()
{
    double length = getMagnitude();

    if (length == 0)
        throw std::runtime_error("Division by zero error");

    *this /= length;
}

Vector3 Vector3::normalized() const
{
    double length = getMagnitude();

    if (length == 0)
        throw std::runtime_error("Division by zero error");

    return *this / length;
}

double Vector3::distanceFrom(const Vector3 &rhs) const
{
    return (*this - rhs).getMagnitude();
}

bool is_close(const Vector3 &lhs, const Vector3 &rhs, double epsilon)
{
    if ((abs(lhs.x - rhs.x) < epsilon) && (abs(lhs.y - rhs.y) < epsilon) && (abs(lhs.z - rhs.z) < epsilon))
        return true;
    return false;
}

std::ostream &operator<<(std::ostream &os, const Vector3 &vec)
{
    os << "(" << vec.x << ", " << vec.y << ", " << vec.z << ")";
    return os;
}
