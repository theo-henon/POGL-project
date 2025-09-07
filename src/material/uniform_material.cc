#include "uniform_material.hh"

namespace pogl
{
    UniformMaterial::UniformMaterial(float diffusion, float specular, float shininess)
        : diffusion_(diffusion)
        , specular_(specular)
        , shininess_(shininess)
    {}

    float UniformMaterial::get_diffusion(__attribute_maybe_unused__ const Vector3f& pos) const
    {
        return diffusion_;
    }

    float UniformMaterial::get_specular(__attribute_maybe_unused__ const Vector3f& pos) const
    {
        return specular_;
    }

    float UniformMaterial::get_shininess(__attribute_maybe_unused__ const Vector3f& pos) const
    {
        return shininess_;
    }
} // namespace isim
