#pragma once
#include <math/Vector3.h>

class Body
{
private:
    Vector3 position, velocity, forceAccumulation, previousAcceleration;
    double mass, inverseMass;
    void updateInverseMass();

public:
    Body();
    Body(double mass);
    Body(Vector3 position, double mass);
    Body(Vector3 position, Vector3 velocity, double mass);

    Vector3 getPosition() const;
    Vector3 getVelocity() const;
    double getMass() const;
    double getInverseMass() const;
    Vector3 getForceAccumulation() const;
    Vector3 getPreviousAcceleration() const;
    double getKineticEnergy() const;
    double getDistance(const Body &b) const;

    void setPosition(const Vector3 &pos);
    void addPosition(const Vector3 &pos);
    void setVelocity(const Vector3 &vel);
    void addVelocity(const Vector3 &vel);
    void setMass(double mass);
    void setPreviousAcceleration(const Vector3 &acc);

    void applyForce(const Vector3 &force);
    void clearForces();
};
