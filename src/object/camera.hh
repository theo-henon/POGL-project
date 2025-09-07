#pragma once

#include "math/matrix_4f.hh"
#include "math/vector_3f.hh"

namespace pogl
{
    class Camera
    {
    public:
        Camera(const Vector3f& center, const Vector3f& eye, const Vector3f& up);

        const Vector3f& get_center() const;
        void set_center(const Vector3f& center);
        const Vector3f& get_eye() const;
        void set_eye(const Vector3f& eye);
        const Vector3f& get_up() const;
        void set_up(const Vector3f& up);
        float get_fov_y() const;
        void set_fov_y(float fov_y);
        float get_z_near() const;
        void set_z_near(float z_near);
        float get_z_far() const;
        void set_z_far(float z_far);
        Matrix4f view_matrix() const;
        Matrix4f projection_matrix(float aspect_ratio) const;

    private:
        Vector3f center_;
        Vector3f eye_;
        Vector3f up_;
        float fov_y_;
        float z_near_;
        float z_far_;
    };
} // namespace pogl