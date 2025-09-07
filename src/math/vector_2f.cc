#include "vector_2f.hh"

namespace pogl
{
    Vector2f::Vector2f(float x, float y)
        : x(x)
        , y(y)
    {}

    Vector2f::Vector2f()
        : x(0.f)
        , y(0.f)
    {}

    std::ostream& operator<<(std::ostream& lhs, const Vector2f& rhs)
    {
        return lhs << "Vector2f(" << rhs.x << ", " << rhs.y << ")";
    }
} // namespace pogl