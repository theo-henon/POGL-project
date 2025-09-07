#include "object.hh"

#include "math/quaternion.hh"

namespace pogl
{
    Object::Object()
        : position_({})
        , rotation_({})
        , scale_({ 1.f, 1.f, 1.f })
        , material_(nullptr)
    {}

    const Vector3f& Object::get_position() const
    {
        return position_;
    }
    void Object::set_position(const Vector3f& position)
    {
        position_ = position;
    }

    const Vector3f& Object::get_rotation() const
    {
        return rotation_;
    }

    void Object::set_rotation(const Vector3f& rotation)
    {
        rotation_ = rotation;
    }

    const Vector3f& Object::get_scale() const
    {
        return scale_;
    }

    void Object::set_scale(const Vector3f& scale)
    {
        scale_ = scale;
    }

    Matrix4f Object::model_matrix() const
    {
        const Matrix4f S = Matrix4f::scale(scale_);
        const Matrix4f R = Matrix4f::rotate(rotation_);
        const Matrix4f T = Matrix4f::translate(position_);

        return T * R * S;
    }

    Material* Object::get_material() const
    {
        return material_;
    }

    void Object::set_material(Material* material)
    {
        material_ = material;
    }
} // namespace pogl