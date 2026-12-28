#include <engine/integrators/symplectic_euler.h>

void SymplecticEuler::advance(std::vector<Body> &bodies, double dt, std::function<std::vector<Vector3>(const std::vector<Body> &)> derivativeFunc)
{
    std::vector<Vector3> accelerations = derivativeFunc(bodies);
    for (int i = 0; i < bodies.size(); i++)
    {
        bodies[i].addVelocity(accelerations[i] * dt);
        bodies[i].addPosition(bodies[i].getVelocity() * dt);
    }
}
