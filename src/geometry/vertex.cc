#include "vertex.hh"

namespace pogl
{
    Vertex::Vertex(const Vector3f& position, const Vector3f& normal, const Vector2f& uv)
        : position(position)
        , normal(normal)
        , uv(uv)
    {}
} // namespace pogl