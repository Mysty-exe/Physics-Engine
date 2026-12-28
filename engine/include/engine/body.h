#pragma once
#include <math/Vector3.h>
#include <engine/transform.h>

class Body
{
private:
    Transform transform;
    Vector3 velocity, angularVelocity, inertiaLocal, forceAccumulation, torqueAccumulation, previousAcceleration;
    double mass, inverseMass;
    Matrix3 inverseTorque;
    void updateInverseMass();

public:
    Body();
    Body(double mass);
    Body(Vector3 position, double mass);
    Body(Vector3 position, Vector3 velocity, double mass);

    Vector3 getPosition() const;
    Vector3 getVelocity() const;
    Vector3 getAngularVelocity() const;
    double getMass() const;
    double getInverseMass() const;
    Vector3 getForceAccumulation() const;
    Vector3 getTorqueAccumulation() const;
    Vector3 getPreviousAcceleration() const;
    double getKineticEnergy() const;
    double getDistance(const Body &b) const;

    void setPosition(const Vector3 &pos);
    void addPosition(const Vector3 &pos);
    void setVelocity(const Vector3 &vel);
    void setAngularVelocity(const Vector3 &angVel);
    void addVelocity(const Vector3 &vel);
    void addAngularVelocity(const Vector3 &angVel);
    void setMass(double mass);
    void setPreviousAcceleration(const Vector3 &acc);

    void applyForce(const Vector3 &force);
    void applyTorque(const Vector3 &torque);
    void clearForces();

    Matrix3 getInertiaMatrix() const;
};
