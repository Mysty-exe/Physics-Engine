#include <engine/force_generators/drag_force.h>

void DragForce::apply(std::vector<Body> &bodies)
{
    double drag = 10;
    for (int i = 0; i < bodies.size(); i++)
    {
        Vector3 speed = bodies[i].getVelocity();
        bodies[i].applyForce(speed * -drag * speed.getMagnitude());
    }
}
