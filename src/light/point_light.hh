#pragma once

#include "light.hh"

namespace pogl
{
    class PointLight : public Light
    {
    public:
        PointLight(const Vector3f& pos, const Color3f& color);
        ~PointLight() override = default;

        const Vector3f& get_position() const override;
        void set_position(const Vector3f& position) override;
        /**
         *
         * @param point Any point
         * @return The normalized direction from the center of the light source to @code point
         */
        Vector3f light_dir(const Vector3f& point) const override;
        Color3f get_color() const override;

    private:
        Vector3f position_;
        Color3f color_;
    };
} // namespace isim
