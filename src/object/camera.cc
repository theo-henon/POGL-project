#include "camera.hh"

#include <cmath>
#include <numbers>

namespace pogl
{
    Camera::Camera(const Vector3f& center, const Vector3f& eye, const Vector3f& up)
        : center_(center)
        , eye_(eye)
        , up_(up)
        , fov_y_(std::numbers::pi_v<float> / 2.f)
        , z_near_(0.05f)
        , z_far_(1000.f)
    {}

    const Vector3f& Camera::get_center() const
    {
        return center_;
    }

    void Camera::set_center(const Vector3f& center)
    {
        center_ = center;
    }

    const Vector3f& Camera::get_eye() const
    {
        return eye_;
    }

    void Camera::set_eye(const Vector3f& eye)
    {
        eye_ = eye;
    }

    const Vector3f& Camera::get_up() const
    {
        return up_;
    }

    void Camera::set_up(const Vector3f& up)
    {
        up_ = up;
    }

    float Camera::get_fov_y() const
    {
        return fov_y_;
    }

    void Camera::set_fov_y(float fov_y)
    {
        fov_y_ = fov_y;
    }

    float Camera::get_z_near() const
    {
        return z_near_;
    }

    void Camera::set_z_near(float z_near)
    {
        z_near_ = z_near;
    }

    float Camera::get_z_far() const
    {
        return z_far_;
    }

    void Camera::set_z_far(float z_far)
    {
        z_far_ = z_far;
    }

    Matrix4f Camera::view_matrix() const
    {
        const Vector3f f = (center_ - eye_).normalize(); // forward
        const Vector3f s = f.cross(up_).normalize(); // side
        const Vector3f u = s.cross(f).normalize(); // up corrected

        Matrix4f view = Matrix4f::identity();

        // Rotation
        view.set_value(0, 0, s.x);
        view.set_value(0, 1, s.y);
        view.set_value(0, 2, s.z);

        view.set_value(1, 0, u.x);
        view.set_value(1, 1, u.y);
        view.set_value(1, 2, u.z);

        view.set_value(2, 0, -f.x);
        view.set_value(2, 1, -f.y);
        view.set_value(2, 2, -f.z);

        // Translation
        view.set_value(0, 3, -s.dot(eye_));
        view.set_value(1, 3, -u.dot(eye_));
        view.set_value(2, 3, f.dot(eye_));

        return view;
    }

    Matrix4f Camera::projection_matrix(float aspect_ratio) const
    {
        Matrix4f projection;

        const float f = 1.0f / std::tan(0.5f * fov_y_); // cotangent(fov/2)

        // Line 0
        projection.set_value(0, 0, f / aspect_ratio);
        projection.set_value(0, 1, 0.f);
        projection.set_value(0, 2, 0.f);
        projection.set_value(0, 3, 0.f);

        // Line 1
        projection.set_value(1, 0, 0.0f);
        projection.set_value(1, 1, f);
        projection.set_value(1, 2, 0.0f);
        projection.set_value(1, 3, 0.0f);

        // Line 2
        // (z_far + z_near)/(z_near - z_far) et (2*z_far*z_near)/(z_near - z_far)
        // -> OpenGL depth (-1..1)
        const float A = (z_far_ + z_near_) / (z_near_ - z_far_);
        const float B = (2.0f * z_far_ * z_near_) / (z_near_ - z_far_);

        projection.set_value(2, 0, 0.f);
        projection.set_value(2, 1, 0.f);
        projection.set_value(2, 2, A);
        projection.set_value(2, 3, B);

        // Ligne 3
        projection.set_value(3, 0, 0.f);
        projection.set_value(3, 1, 0.f);
        projection.set_value(3, 2, -1.f);
        projection.set_value(3, 3, 0.f);

        return projection;
    }
} // namespace pogl