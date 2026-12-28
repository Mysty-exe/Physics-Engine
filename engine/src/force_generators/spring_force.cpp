#include <engine/force_generators/spring_force.h>

SpringForce::SpringForce(int firstBody, int secondBody, double stiffness, double restLength, double damping)
{
    this->firstBody = firstBody;
    this->secondBody = secondBody;
    this->stiffness = stiffness;
    this->restLength = restLength;
    this->damping = damping;
}

void SpringForce::apply(std::vector<Body> &bodies)
{
    Body &b1 = bodies[firstBody];
    Body &b2 = bodies[secondBody];

    Vector3 dir = (b1.getPosition() - b2.getPosition()).normalized();
    double distance = b1.getDistance(b2);

    double springForce = -stiffness * (distance - restLength);

    double relativeVelocity = (b1.getVelocity() - b2.getVelocity()).dot(dir);
    double dampingForce = -damping * relativeVelocity;

    Vector3 force = dir * (springForce + dampingForce);

    b1.applyForce(force);
    b2.applyForce(force * -1);
}