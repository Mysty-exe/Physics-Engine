#include <engine/integrators/explicit_euler.h>

void ExplicitEuler::advance(std::vector<Body> &bodies, double dt, std::function<std::vector<Vector3>(const std::vector<Body> &)> derivativeFunc)
{
    std::vector<Vector3> accelerations = derivativeFunc(bodies);
    for (int i = 0; i < bodies.size(); i++)
    {
        bodies[i].addPosition(bodies[i].getVelocity() * dt);
        bodies[i].addVelocity(accelerations[i] * dt);
    }
}
