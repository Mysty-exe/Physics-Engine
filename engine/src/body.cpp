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
    this->position = position;
    this->mass = mass;
    updateInverseMass();
}

Body::Body(Vector3 position, Vector3 velocity, double mass)
{
    this->position = position;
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
    return position;
}

Vector3 Body::getVelocity() const
{
    return velocity;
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
    position = pos;
}

void Body::addPosition(const Vector3 &pos)
{
    position += pos;
}

void Body::setVelocity(const Vector3 &vel)
{
    velocity = vel;
}

void Body::addVelocity(const Vector3 &vel)
{
    velocity += vel;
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

void Body::clearForces()
{
    forceAccumulation = Vector3();
}
