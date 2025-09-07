#include "quaternion.hh"

#include <cmath>

namespace pogl
{
    Quaternion::Quaternion()
        : w(1.f)
        , x(0.f)
        , y(0.f)
        , z(0.f)
    {}

    Quaternion::Quaternion(float w, float x, float y, float z)
        : w(w)
        , x(x)
        , y(y)
        , z(z)
    {}

    Quaternion& Quaternion::normalize()
    {
        float magnitude = std::sqrtf(w * w + x * x + y * y + z * z);
        if (magnitude > 0.f)
        {
            w /= magnitude;
            x /= magnitude;
            y /= magnitude;
            z /= magnitude;
        }
        return *this;
    }

    Quaternion Quaternion::from_euler(float pitch, float yaw, float roll)
    {
        float cy = std::cos(yaw * 0.5f);
        float sy = std::sin(yaw * 0.5f);
        float cp = std::cos(pitch * 0.5f);
        float sp = std::sin(pitch * 0.5f);
        float cr = std::cos(roll * 0.5f);
        float sr = std::sin(roll * 0.5f);

        Quaternion q;
        q.w = cy * cp * cr + sy * sp * sr;
        q.x = cy * sp * cr + sy * cp * sr;
        q.y = sy * cp * cr - cy * sp * sr;
        q.z = cy * cp * sr - sy * sp * cr;
        return q.normalize();
    }

    Matrix4f Quaternion::to_matrix(const Quaternion& q)
    {
        float w = q.w, x = q.x, y = q.y, z = q.z;

        return Matrix4f({
            1 - 2*y*y - 2*z*z,    2*x*y + 2*z*w,        2*x*z - 2*y*w,        0,
            2*x*y - 2*z*w,        1 - 2*x*x - 2*z*z,    2*y*z + 2*x*w,        0,
            2*x*z + 2*y*w,        2*y*z - 2*x*w,        1 - 2*x*x - 2*y*y,    0,
            0,                    0,                    0,                    1
        });
    }

} // namespace pogl