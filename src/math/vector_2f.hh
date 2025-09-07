#pragma once

#include <ostream>

namespace pogl
{
    class Vector2f
    {
    public:
        float x;
        float y;

        Vector2f(float x, float y);
        Vector2f();
        Vector2f(const Vector2f& other) = default;
        ~Vector2f() = default;

        friend std::ostream& operator<<(std::ostream& lhs, const Vector2f& rhs);
    };
} // namespace pogl
