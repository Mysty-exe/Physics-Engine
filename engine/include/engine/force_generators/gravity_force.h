#pragma once
#include <iostream>
#include <vector>
#include <engine/force_generator.h>
#include <engine/body.h>

class GravityForce : public ForceGenerator
{
private:
    double G;

public:
    GravityForce();
    void apply(std::vector<Body> &bodies) override;
};

class UniformGravityForce : public ForceGenerator
{
private:
    double acceleration;

public:
    UniformGravityForce();
    void apply(std::vector<Body> &bodies) override;
};
