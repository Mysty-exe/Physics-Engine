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
    Vector3 force;
    double distance = bodies[firstBody].getDistance(bodies[secondBody]);
    double forceMag = -stiffness * (distance - restLength);

    bodies[firstBody].applyForce((bodies[secondBody].getPosition() - bodies[firstBody].getPosition()).normalized() * forceMag);
    bodies[secondBody].applyForce((bodies[firstBody].getPosition() - bodies[secondBody].getPosition()).normalized() * forceMag);
}