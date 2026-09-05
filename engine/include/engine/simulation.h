#pragma once
#include <iostream>
#include <engine/force_generator.h>
#include <engine/integrators/explicit_euler.h>
#include <engine/integrators/symplectic_euler.h>
#include <engine/integrators/velocity_verlet.h>
#include <engine/integrators/rk4.h>
#include <engine/body.h>

class Simulation
{
private:
    std::vector<Body> bodies;
    std::vector<std::unique_ptr<ForceGenerator>> forces;
    std::unique_ptr<Integrator> integrator;

public:
    Simulation();
    void addBody(Body &b);
    void addForce(std::unique_ptr<ForceGenerator> f);
    void step(double dt);

    std::vector<Vector3> computeAccelerations(const std::vector<Body> &bodies);

    std::vector<Body> getBodies() const;
    Body getBody(int index) const;
};
