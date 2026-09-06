#pragma once
#include <iostream>
#include <engine/force_generator.h>
#include <engine/force_generators/gravity_force.h>
#include <engine/force_generators/drag_force.h>
#include <engine/integrators/explicit_euler.h>
#include <engine/integrators/symplectic_euler.h>
#include <engine/integrators/velocity_verlet.h>
#include <engine/integrators/rk4.h>
#include <engine/body.h>

enum IntegratorType
{
    Explicit,
    Symplectic,
    Velocity,
    RK4
};

class Simulation
{
private:
    std::vector<Body> bodies;
    std::vector<std::shared_ptr<ForceGenerator>> forces;
    std::unique_ptr<Integrator> integrator;

public:
    void setIntegrator(IntegratorType integrator);
    void addBody(Body &b);
    void addForce(std::shared_ptr<ForceGenerator> f);
    void step(double dt);

    double computeKineticEnergy();
    double computePotentialEnergy();
    double computeTotalEnergy();

    std::vector<Vector3> computeAccelerations(const std::vector<Body> &bodies);

    std::vector<Body> getBodies() const;
    Body getBody(int index) const;
};
