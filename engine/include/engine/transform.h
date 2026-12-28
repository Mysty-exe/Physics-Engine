#pragma once
#include <iostream>
#include <math/Vector3.h>
#include <math/Quaternion.h>

struct Transform
{
public:
    Vector3 position;
    Quaternion orientation;
};