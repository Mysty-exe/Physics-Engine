#include <iostream>
#include <engine/simulation.h>

int main()
{
    Body b1 = Body(Vector3(0, 0, 0), 0);
    Body b2 = Body(Vector3(0.1, 0, 0), 10);

    Simulation simulation;
    simulation.setIntegrator(IntegratorType::RK4);
    simulation.addForce(std::make_unique<SpringForce>(0, 1, 0.5, 0.2, 0));
    simulation.addBody(b1);
    simulation.addBody(b2);

    double startEnergy = simulation.computeTotalEnergy();
    for (int i = 0; i < 10000; i++)
    {
        std::cout << simulation.getBody(0).getPosition().getX() << ", " << simulation.getBody(1).getPosition().getX() << std::endl;
        simulation.step(0.1);
    }
    double endEnergy = simulation.computeTotalEnergy();

    return 0;
}
