#pragma once
#include <iostream>
#include <vector>
#include <engine/force_generator.h>
#include <engine/body.h>

class GravityForce : public ForceGenerator
{
private:
    static double G;

public:
    static double getG();
    void apply(std::vector<Body> &bodies) override;
};

class UniformGravityForce : public ForceGenerator
{
private:
    static double acceleration;

public:
    static double getAcceleration();
    void apply(std::vector<Body> &bodies) override;
};
