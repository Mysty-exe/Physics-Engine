#pragma once
#include <engine/integrator.h>

class SymplecticEuler : public Integrator
{
public:
    void advance(std::vector<Body> &bodies, double dt, std::function<std::vector<Vector3>(const std::vector<Body> &)> derivativeFunc) override;
};
