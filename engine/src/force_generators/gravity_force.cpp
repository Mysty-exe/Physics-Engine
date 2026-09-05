#include <engine/force_generators/gravity_force.h>

GravityForce::GravityForce() : ForceGenerator()
{
    G = 6.674 * pow(10, -11);
}

void GravityForce::apply(std::vector<Body> &bodies)
{
    for (int i = 0; i < bodies.size(); i++)
    {
        for (int j = i + 1; j < bodies.size(); j++)
        {
            Vector3 direction = (bodies[j].getPosition() - bodies[i].getPosition()).normalized();
            double force = G * bodies[i].getMass() * bodies[j].getMass() / pow(bodies[i].getPosition().distanceFrom(bodies[j].getPosition()), 2);
            bodies[i].applyForce(direction * force);
            bodies[j].applyForce(direction * -force);
        }
    }
}

UniformGravityForce::UniformGravityForce() : ForceGenerator()
{
    acceleration = 9.81;
}

void UniformGravityForce::apply(std::vector<Body> &bodies)
{
    for (int i = 0; i < bodies.size(); i++)
    {
        bodies[i].applyForce(Vector3(0, -1, 0) * (acceleration * bodies[i].getMass()));
    }
}
