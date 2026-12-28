#pragma once
#include <iostream>
#include <vector>
#include <engine/force_generator.h>
#include <engine/body.h>

class DragForce : public ForceGenerator
{
private:
    double dragConstant;

public:
    DragForce(double dragConstant);
    void apply(std::vector<Body> &bodies) override;
};