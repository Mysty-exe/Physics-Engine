#include <engine/simulation.h>

Simulation::Simulation()
{
    integrator = std::make_unique<RungeKetta4>();
}

void Simulation::addBody(Body &b)
{
    bodies.push_back(b);
}

void Simulation::addForce(std::unique_ptr<ForceGenerator> f)
{
    forces.push_back(std::move(f));
}

void Simulation::step(double dt)
{
    for (auto &b : bodies)
        b.clearForces();

    std::function<std::vector<Vector3>(const std::vector<Body> &)> func = [this](const std::vector<Body> &bodies)
    {
        return computeAccelerations(bodies);
    };

    integrator->advance(bodies, dt, func);
}

std::vector<Vector3> Simulation::computeAccelerations(const std::vector<Body> &bodies)
{
    std::vector<Body> workingCopy = bodies;
    std::vector<Vector3> accelerations;

    for (auto &b : workingCopy)
        b.clearForces();

    for (auto &f : forces)
        f->apply(workingCopy);

    for (auto &b : workingCopy)
    {
        accelerations.push_back(b.getForceAccumulation() * b.getInverseMass());
    }

    return accelerations;
}

std::vector<Body> Simulation::getBodies() const
{
    return bodies;
}

Body Simulation::getBody(int index) const
{
    return bodies[index];
}
