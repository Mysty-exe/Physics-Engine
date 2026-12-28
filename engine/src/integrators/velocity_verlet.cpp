#include <engine/integrators/velocity_verlet.h>

void VelocityVerlet::advance(std::vector<Body> &bodies, double dt, std::function<std::vector<Vector3>(const std::vector<Body> &)> derivativeFunc)
{
    for (int i = 0; i < bodies.size(); i++)
    {
        bodies[i].addPosition(bodies[i].getVelocity() * dt + bodies[i].getPreviousAcceleration() * 0.5 * pow(dt, 2));
    }

    std::vector<Vector3> accelerations = derivativeFunc(bodies);
    for (int i = 0; i < bodies.size(); i++)
    {
        bodies[i].addVelocity((bodies[i].getPreviousAcceleration() + accelerations[i]) * 0.5 * dt);
        bodies[i].setPreviousAcceleration(accelerations[i]);
    }
}
