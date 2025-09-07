#pragma once

#include "material.hh"

namespace pogl
{
    class UniformMaterial : public Material
    {
    public:
        UniformMaterial(float diffusion, float specular, float shininess);
        UniformMaterial(const UniformMaterial& other) = default;
        ~UniformMaterial() override = default;

        float get_diffusion(const Vector3f& pos) const override;
        float get_specular(const Vector3f& pos) const override;
        float get_shininess(const Vector3f& pos) const override;

    private:
        float diffusion_;
        float specular_;
        float shininess_;
    };
} // namespace isim
