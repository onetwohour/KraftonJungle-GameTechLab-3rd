#pragma once

struct FVertexFont
{
    float x, y, z;
    float u, v;

    FVertexFont() = default;

    FVertexFont(float inX, float inY, float inZ, float inU, float inV)
        : x(inX), y(inY), z(inZ), u(inU), v(inV)
    {
    }
};