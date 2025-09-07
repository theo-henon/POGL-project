#pragma once

#include "math/vector_3f.hh"


namespace pogl
{
    using Color3f = Vector3f;

    class Material
    {
    public:
        Material() = default;
        virtual ~Material() = default;

        virtual float get_diffusion(const Vector3f& pos) const = 0;
        virtual float get_specular(const Vector3f& pos) const = 0;
        virtual float get_shininess(const Vector3f& pos) const = 0;
    };
} // namespace renderer
