#include <engine/integrators/rk4.h>

void RungeKutta4::advance(std::vector<Body> &bodies, double dt, std::function<std::vector<Vector3>(const std::vector<Body> &)> derivativeFunc)
{
    std::vector<Vector3> v1, v2, v3, v4;
    std::vector<Vector3> a1 = derivativeFunc(bodies);
    std::vector<Body> tempBodies;

    tempBodies = bodies;
    for (const Body &b : bodies)
    {
        v1.push_back(b.getVelocity());
    }

    for (int i = 0; i < tempBodies.size(); i++)
    {
        tempBodies[i].setPosition(bodies[i].getPosition() + v1[i] * dt * 0.5);
        tempBodies[i].setVelocity(bodies[i].getVelocity() + a1[i] * dt * 0.5);
    }

    std::vector<Vector3> a2 = derivativeFunc(tempBodies);
    for (const Body &b : tempBodies)
        v2.push_back(b.getVelocity());

    for (int i = 0; i < tempBodies.size(); i++)
    {
        tempBodies[i].setPosition(bodies[i].getPosition() + v2[i] * dt * 0.5);
        tempBodies[i].setVelocity(bodies[i].getVelocity() + a2[i] * dt * 0.5);
    }

    std::vector<Vector3> a3 = derivativeFunc(tempBodies);
    for (const Body &b : tempBodies)
        v3.push_back(b.getVelocity());

    for (int i = 0; i < tempBodies.size(); i++)
    {
        tempBodies[i].setPosition(bodies[i].getPosition() + v3[i] * dt);
        tempBodies[i].setVelocity(bodies[i].getVelocity() + a3[i] * dt);
    }

    std::vector<Vector3> a4 = derivativeFunc(tempBodies);
    for (const Body &b : tempBodies)
        v4.push_back(b.getVelocity());

    for (int i = 0; i < bodies.size(); i++)
    {
        bodies[i].addPosition((v1[i] + v2[i] * 2 + v3[i] * 2 + v4[i]) * (dt / 6));
        bodies[i].addVelocity((a1[i] + a2[i] * 2 + a3[i] * 2 + a4[i]) * (dt / 6));
    }
}
