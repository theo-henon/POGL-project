#pragma once

#include "math/vector_3f.hh"

namespace pogl
{
    using Color3f = Vector3f;

    class Light
    {
    public:
        Light() = default;
        virtual ~Light() = default;

        virtual const Vector3f& get_position() const = 0;
        virtual void set_position(const Vector3f& position) = 0;
        virtual Vector3f light_dir(const Vector3f& point) const = 0;
        virtual Color3f get_color() const = 0;
    };
} // namespace isim
