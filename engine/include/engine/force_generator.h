#pragma once
#include <iostream>
#include <vector>
#include <engine/body.h>

class ForceGenerator
{
public:
    virtual void apply(std::vector<Body> &bodies) = 0;
    virtual ~ForceGenerator() = default;
};
