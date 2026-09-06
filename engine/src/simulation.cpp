#include <engine/simulation.h>

void Simulation::setIntegrator(IntegratorType integrator)
{
    if (integrator == IntegratorType::Explicit)
        this->integrator = std::make_unique<ExplicitEuler>();
    if (integrator == IntegratorType::Symplectic)
        this->integrator = std::make_unique<SymplecticEuler>();
    if (integrator == IntegratorType::Velocity)
        this->integrator = std::make_unique<VelocityVerlet>();
    if (integrator == IntegratorType::RK4)
        this->integrator = std::make_unique<RungeKetta4>();
}

void Simulation::addBody(Body &b)
{
    bodies.push_back(b);
}

void Simulation::addForce(std::shared_ptr<ForceGenerator> f)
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

double Simulation::computeKineticEnergy()
{
    double kEnergy = 0;
    for (const Body &b : bodies)
    {
        kEnergy += b.getKineticEnergy();
    }

    return kEnergy;
}

double Simulation::computePotentialEnergy()
{
    double pEnergy = 0;

    for (int i = 0; i < bodies.size(); i++)
    {
        for (int j = i + 1; j < bodies.size(); j++)
        {
            pEnergy += (-GravityForce::getG() * bodies[i].getMass() * bodies[j].getMass()) / bodies[i].getPosition().distanceFrom(bodies[j].getPosition());
        }
    }

    return pEnergy;
}

double Simulation::computeTotalEnergy()
{
    return computeKineticEnergy() + computePotentialEnergy();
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
