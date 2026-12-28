#include <math/Vector4.h>

Vector4::Vector4()
{
    this->x = 0;
    this->y = 0;
    this->z = 0;
    this->w = 0;
}

Vector4::Vector4(double x, double y, double z, double w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

Vector4::Vector4(Vector3 vector, double w)
{
    this->x = vector.getX();
    this->y = vector.getY();
    this->z = vector.getZ();
    this->w = w;
}

double Vector4::getX() const
{
    return x;
}

double Vector4::getY() const
{
    return y;
}

double Vector4::getZ() const
{
    return z;
}

double Vector4::getW() const
{
    return w;
}

void Vector4::setX(double x)
{
    this->x = x;
}

void Vector4::setY(double y)
{
    this->y = y;
}

void Vector4::setZ(double z)
{
    this->z = z;
}

void Vector4::setW(double w)
{
    this->w = w;
}

void Vector4::setVector(double x, double y, double z, double w)
{
    this->x = x;
    this->y = y;
    this->z = z;
    this->w = w;
}

double Vector4::operator[](int index) const
{
    if (index < 0 || index > 3)
        throw std::out_of_range("Index out of bounds");

    if (index == 0)
        return x;
    else if (index == 1)
        return y;
    else if (index == 2)
        return z;
    else
        return w;
}

Vector4 Vector4::operator+(const Vector4 &rhs) const
{
    return Vector4(this->x + rhs.x, this->y + rhs.y, this->z + rhs.z, this->w + rhs.w);
}

Vector4 Vector4::operator-(const Vector4 &rhs) const
{
    return Vector4(this->x - rhs.x, this->y - rhs.y, this->z - rhs.z, this->w - rhs.w);
}

Vector4 Vector4::operator*(double scalar) const
{
    return Vector4(this->x * scalar, this->y * scalar, this->z * scalar, this->w * scalar);
}

Vector4 Vector4::operator/(double scalar) const
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    return Vector4(this->x / scalar, this->y / scalar, this->z / scalar, this->w / scalar);
}

Vector4 &Vector4::operator+=(const Vector4 &rhs)
{
    x += rhs.x;
    y += rhs.y;
    z += rhs.z;
    w += rhs.w;

    return *this;
}

Vector4 &Vector4::operator-=(const Vector4 &rhs)
{
    x -= rhs.x;
    y -= rhs.y;
    z -= rhs.z;
    w -= rhs.w;

    return *this;
}

Vector4 &Vector4::operator*=(double scalar)
{
    x *= scalar;
    y *= scalar;
    z *= scalar;
    w *= scalar;

    return *this;
}

Vector4 &Vector4::operator/=(double scalar)
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    x /= scalar;
    y /= scalar;
    z /= scalar;
    w /= scalar;

    return *this;
}

bool Vector4::operator==(const Vector4 &rhs) const
{
    if (x == rhs.x && y == rhs.y && z == rhs.z && w == rhs.w)
        return true;
    return false;
}

bool Vector4::operator!=(const Vector4 &rhs) const
{
    return !(*this == rhs);
}

double Vector4::getMagnitude() const
{
    return sqrt(getMagnitudeSqrd());
}

double Vector4::getMagnitudeSqrd() const
{
    return this->x * this->x + this->y * this->y + this->z * this->z;
}

void Vector4::normalize()
{
    double length = getMagnitude();

    if (length == 0)
        throw std::runtime_error("Division by zero error");

    *this = Vector4(x / length, y / length, z / length, w);
}

Vector4 Vector4::normalized() const
{
    double length = getMagnitude();

    if (length == 0)
        throw std::runtime_error("Division by zero error");

    return Vector4(x / length, y / length, z / length, w);
}

double Vector4::distanceFrom(const Vector4 &rhs) const
{
    return (*this - rhs).getMagnitude();
}

bool is_close(const Vector4 &lhs, const Vector4 &rhs, double epsilon)
{
    if ((abs(lhs.x - rhs.x) < epsilon) && (abs(lhs.y - rhs.y) < epsilon) && (abs(lhs.z - rhs.z) < epsilon) && (abs(lhs.w - rhs.w) < epsilon))
        return true;
    return false;
}

std::ostream &operator<<(std::ostream &os, const Vector4 &vec)
{
    os << "(" << vec.x << ", " << vec.y << ", " << vec.z << ", " << vec.w << ")";
    return os;
}
