#pragma once
#include "Vector3.hpp"


struct Vertex
{
    void Init_Vertex(float x, float y, float z)
    {
        this->v.x = x;
        this->v.y = y;
        this->v.z = z;
    }
    Vec3 v;
};