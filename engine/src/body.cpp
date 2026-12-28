#include <engine/body.h>

Body::Body()
{
    mass = 0;
    inverseMass = 0;
}

Body::Body(double mass)
{
    this->mass = mass;
    updateInverseMass();
}

Body::Body(Vector3 position, double mass)
{
    transform.position = position;
    this->mass = mass;
    updateInverseMass();
}

Body::Body(Vector3 position, Vector3 velocity, double mass)
{
    transform.position = position;
    this->velocity = velocity;
    this->mass = mass;
    updateInverseMass();
}

void Body::updateInverseMass()
{
    if (mass != 0)
        this->inverseMass = 1 / mass;
    else
        this->inverseMass = 0;
}

Vector3 Body::getPosition() const
{
    return transform.position;
}

Vector3 Body::getVelocity() const
{
    return velocity;
}

Vector3 Body::getAngularVelocity() const
{
    return angularVelocity;
}

double Body::getMass() const
{
    return mass;
}

double Body::getInverseMass() const
{
    return inverseMass;
}

Vector3 Body::getForceAccumulation() const
{
    return forceAccumulation;
}

Vector3 Body::getTorqueAccumulation() const
{
    return torqueAccumulation;
}

Vector3 Body::getPreviousAcceleration() const
{
    return previousAcceleration;
}

double Body::getKineticEnergy() const
{
    return 0.5 * mass * velocity.getMagnitudeSqrd();
}

double Body::getDistance(const Body &b) const
{
    return getPosition().distanceFrom(b.getPosition());
}

void Body::setPosition(const Vector3 &pos)
{
    transform.position = pos;
}

void Body::addPosition(const Vector3 &pos)
{
    transform.position += pos;
}

void Body::setVelocity(const Vector3 &vel)
{
    velocity = vel;
}

void Body::setAngularVelocity(const Vector3 &angVel)
{
    angularVelocity = angVel;
}

void Body::addVelocity(const Vector3 &vel)
{
    velocity += vel;
}

void Body::addAngularVelocity(const Vector3 &angVel)
{
    angularVelocity += angVel;
}

void Body::setMass(double mass)
{
    this->mass = mass;
    updateInverseMass();
}

void Body::setPreviousAcceleration(const Vector3 &acc)
{
    previousAcceleration = acc;
}

void Body::applyForce(const Vector3 &force)
{
    forceAccumulation += force;
}

void Body::applyTorque(const Vector3 &torque)
{
    torqueAccumulation += torque;
}

void Body::clearForces()
{
    forceAccumulation = Vector3();
}

Matrix3 Body::getInertiaMatrix() const
{
    Matrix3 localInertia = Matrix3(Vector3(inertiaLocal.getX(), 0, 0), Vector3(0, inertiaLocal.getY(), 0), Vector3(0, 0, inertiaLocal.getZ()));
    Matrix3 orientationMat = transform.orientation.toMatrix();
    return orientationMat * localInertia * orientationMat.transpose();
}