#include "point_light.hh"

namespace pogl
{
    PointLight::PointLight(const Vector3f& pos, const Color3f& color)
        : position_(pos)
        , color_(color)
    {}

    const Vector3f& PointLight::get_position() const
    {
        return position_;
    }

    void PointLight::set_position(const Vector3f& position)
    {
        position_ = position;
    }

    Vector3f PointLight::light_dir(const Vector3f& point) const
    {
        return (position_ - point).normalize();
    }

    Color3f PointLight::get_color() const
    {
        return color_;
    }
} // namespace isim
