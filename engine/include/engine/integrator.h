#pragma once
#include <iostream>
#include <vector>
#include <functional>
#include <engine/body.h>

class Integrator
{
public:
    virtual void advance(std::vector<Body> &bodies, double dt, std::function<std::vector<Vector3>(const std::vector<Body> &)> derivativeFunc) = 0;
    virtual ~Integrator() = default;
};
