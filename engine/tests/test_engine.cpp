#include <iostream>
#include <engine/simulation.h>

int main()
{
    Body b1 = Body(Vector3(0, 0, 0), Vector3(0, 1, 0), 1000);
    Body b2 = Body(Vector3(1, 0, 0), 1);
    b2.setVelocity(Vector3(0, 1, 0) * sqrt(GravityForce::getG() * b1.getMass()) / (b1.getPosition().distanceFrom(b2.getPosition())));

    Simulation simulation;
    simulation.setIntegrator(IntegratorType::RK4);
    simulation.addForce(std::make_unique<DragForce>(DragForce(10)));
    simulation.addForce(std::make_unique<UniformGravityForce>());
    simulation.addBody(b1);
    // simulation.addBody(b2);

    double startEnergy = simulation.computeTotalEnergy();
    for (int i = 0; i < 10000; i++)
    {
        std::cout << simulation.getBody(0).getVelocity().getMagnitude() << std::endl;
        simulation.step(0.1);
    }
    double endEnergy = simulation.computeTotalEnergy();

    // std::cout << "Start Energy: " << startEnergy << std::endl;
    // std::cout << "End Energy: " << endEnergy << std::endl;
    // std::cout << "Energy Loss: " << endEnergy - startEnergy << std::endl;

    return 0;
}