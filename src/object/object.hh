#pragma once
#include "math/matrix_4f.hh"
#include "math/vector_3f.hh"
#include "../geometry/mesh.hh"
#include "material/material.hh"
#include "renderer/mesh_renderer.hh"

namespace pogl
{
    class Object
    {
    public:
        Object();
        virtual ~Object() = default;

        const Vector3f& get_position() const;
        void set_position(const Vector3f& position);
        const Vector3f& get_rotation() const;
        void set_rotation(const Vector3f& rotation);
        const Vector3f& get_scale() const;
        void set_scale(const Vector3f& scale);
        Matrix4f model_matrix() const;
        Material* get_material() const;
        void set_material(Material* material);
        virtual Vector3f get_center() const = 0;
        virtual const Mesh& get_mesh() const = 0;

    private:
        Vector3f position_;
        Vector3f rotation_;
        Vector3f scale_;
        Material* material_;
    };
} // namespace pogl
