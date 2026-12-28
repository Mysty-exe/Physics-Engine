#include <engine/force_generators/drag_force.h>

DragForce::DragForce(double dragConstant)
{
    this->dragConstant = dragConstant;
}

void DragForce::apply(std::vector<Body> &bodies)
{
    for (int i = 0; i < bodies.size(); i++)
    {
        Vector3 speed = bodies[i].getVelocity();
        bodies[i].applyForce(speed * -dragConstant * speed.getMagnitude());
    }
}
