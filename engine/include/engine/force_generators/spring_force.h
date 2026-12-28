#pragma once
#include <iostream>
#include <vector>
#include <engine/force_generator.h>
#include <engine/body.h>

class SpringForce : public ForceGenerator
{
private:
    int firstBody, secondBody;
    double stiffness, restLength, damping;

public:
    SpringForce(int firstBody, int secondBody, double stiffness, double restLength, double damping = 0);
    void apply(std::vector<Body> &bodies) override;
};