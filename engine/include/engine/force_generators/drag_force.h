#pragma once
#include <iostream>
#include <vector>
#include <engine/force_generator.h>
#include <engine/body.h>

class DragForce : public ForceGenerator
{
private:
public:
    void apply(std::vector<Body> &bodies) override;
};