#include <iostream>
#include <engine/simulation.h>
#include <engine/force_generators/gravity_force.h>

int main()
{
    Body b1 = Body(Vector3(0, 100, 0), 100);
    Simulation simulation;
    simulation.addForce(std::make_unique<UniformGravityForce>());
    simulation.addBody(b1);

    for (int i = 0; i < 10000; i++)
    {
        simulation.step(0.01);
    }

    std::cout << simulation.getBody(0).getPosition().getY() << std::endl;
    std::cout << 100 - 9.81 * pow((10000 * 0.01), 2) * 0.5 << std::endl;

    return 0;
}