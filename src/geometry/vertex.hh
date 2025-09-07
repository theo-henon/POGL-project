#pragma once
#include "math/vector_2f.hh"
#include "math/vector_3f.hh"

namespace pogl
{
    struct Vertex
    {
        explicit Vertex(const Vector3f& position, const Vector3f& normal = {}, const Vector2f& uv = {});

        Vector3f position;
        Vector3f normal;
        Vector2f uv;
    };
} // namespace pogl
