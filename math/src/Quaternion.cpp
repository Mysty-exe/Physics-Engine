#include <math/Quaternion.h>

Quaternion::Quaternion()
{
    *this = Quaternion::Identity();
}

Quaternion::Quaternion(double scalar, Vector3 vector)
{
    this->a = scalar;
    this->b = vector.getX();
    this->c = vector.getY();
    this->d = vector.getZ();
}

Quaternion::Quaternion(double a, double b, double c, double d)
{
    this->a = a;
    this->b = b;
    this->c = c;
    this->d = d;
}

Quaternion Quaternion::fromAxisAngle(Vector3 axis, double angle)
{
    axis.normalize();
    return Quaternion(cos(angle / 2), axis.getX() * sin(angle / 2), axis.getY() * sin(angle / 2), axis.getZ() * sin(angle / 2));
}

Quaternion Quaternion::Identity()
{
    return Quaternion(1, 0, 0, 0);
}

Quaternion Quaternion::Zero()
{
    return Quaternion(0, 0, 0, 0);
}

Vector3 Quaternion::getVector() const
{
    return Vector3(b, c, d);
}

Quaternion Quaternion::operator+(const Quaternion &rhs) const
{
    return Quaternion(a + rhs.a, b + rhs.b, c + rhs.c, d + rhs.d);
}

Quaternion Quaternion::operator-(const Quaternion &rhs) const
{
    return Quaternion(a - rhs.a, b - rhs.b, c - rhs.c, d - rhs.d);
}

Quaternion Quaternion::operator*(const Quaternion &rhs) const
{
    Vector3 result = rhs.getVector() * a + getVector() * rhs.a + getVector().cross(rhs.getVector());
    return Quaternion(a * rhs.a - getVector().dot(rhs.getVector()), result.getX(), result.getY(), result.getZ());
}

Quaternion Quaternion::operator*(double scalar) const
{
    return Quaternion(a * scalar, b * scalar, c * scalar, d * scalar);
}

Quaternion Quaternion::operator/(double scalar) const
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    return Quaternion(a / scalar, b / scalar, c / scalar, d / scalar);
}

Quaternion &Quaternion::operator+=(const Quaternion &rhs)
{
    a += rhs.a;
    b += rhs.b;
    c += rhs.c;
    d += rhs.d;
    return *this;
}

Quaternion &Quaternion::operator-=(const Quaternion &rhs)
{
    a -= rhs.a;
    b -= rhs.b;
    c -= rhs.c;
    d -= rhs.d;
    return *this;
}

Quaternion &Quaternion::operator*=(const Quaternion &rhs)
{
    Vector3 result = rhs.getVector() * a + getVector() * rhs.a + getVector().cross(rhs.getVector());
    a = this->a * rhs.a - getVector().dot(rhs.getVector());
    b = result.getX();
    c = result.getY();
    d = result.getZ();
    return *this;
}

Quaternion &Quaternion::operator*=(double scalar)
{
    a *= scalar;
    b *= scalar;
    c *= scalar;
    d *= scalar;
    return *this;
}

Quaternion &Quaternion::operator/=(double scalar)
{
    if (scalar == 0)
        throw std::runtime_error("Division by zero error");

    a /= scalar;
    b /= scalar;
    c /= scalar;
    d /= scalar;
    return *this;
}

bool Quaternion::operator==(const Quaternion &rhs) const
{
    return (a == rhs.a && b == rhs.b && c == rhs.c && d == rhs.d);
}

bool Quaternion::operator!=(const Quaternion &rhs) const
{
    return !(*this == rhs);
}

double Quaternion::getMagnitude() const
{
    return sqrt(getMagnitudeSqrd());
}

double Quaternion::getMagnitudeSqrd() const
{
    return pow(a, 2) + pow(b, 2) + pow(c, 2) + pow(d, 2);
}

Quaternion Quaternion::conjugate() const
{
    return Quaternion(a, b * -1, c * -1, d * -1);
}

Quaternion Quaternion::inverse() const
{
    double mag = getMagnitudeSqrd();
    if (mag == 0)
        throw std::runtime_error("Division by zero error");

    return conjugate() / mag;
}

Quaternion Quaternion::normalized() const
{
    double mag = getMagnitude();
    if (mag == 0)
        throw std::runtime_error("Division by zero error");

    return *this / mag;
}

void Quaternion::normalize()
{
    double mag = getMagnitude();
    if (mag == 0)
        throw std::runtime_error("Division by zero error");

    *this /= mag;
}

void Quaternion::rotate(Vector3 &vector) const
{
    Quaternion q = Quaternion(0, vector);
    vector = (*this * q * inverse()).getVector();
}

Vector3 Quaternion::rotated(const Vector3 vector) const
{
    Quaternion q = Quaternion(0, vector);
    return (*this * q * inverse()).getVector();
}

Matrix3 Quaternion::toMatrix() const
{
    Quaternion q = normalized();

    return Matrix3(
        Vector3(1 - (2 * pow(q.c, 2)) - (2 * pow(q.d, 2)), (2 * q.b * q.c + 2 * q.a * q.d), (2 * q.b * q.d - 2 * q.a * q.c)),
        Vector3((2 * q.b * q.c - 2 * q.a * q.d), 1 - (2 * pow(q.b, 2)) - (2 * pow(q.d, 2)), (2 * q.c * q.d + 2 * q.a * q.b)),
        Vector3((2 * q.b * q.d + 2 * q.a * q.c), (2 * q.c * q.d - 2 * q.a * q.b), 1 - (2 * pow(q.b, 2)) - (2 * pow(q.c, 2))));
}

bool is_close(const Quaternion &lhs, const Quaternion &rhs, double epsilon)
{
    if ((abs(lhs.a - rhs.a) < epsilon) && (abs(lhs.b - rhs.b) < epsilon) && (abs(lhs.c - rhs.c) < epsilon) && (abs(lhs.d - rhs.d) < epsilon))
        return true;
    return false;
}

std::ostream &operator<<(std::ostream &os, const Quaternion &vec)
{
    os << "(" << vec.a << ", " << vec.b << ", " << vec.c << ", " << vec.d << ")";
    return os;
}
