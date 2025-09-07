#pragma once
#include "matrix_4f.hh"

namespace pogl
{
    struct Quaternion
    {
        float w;
        float x;
        float y;
        float z;

        Quaternion();
        Quaternion(float w, float x, float y, float z);

        Quaternion& normalize();

        static Quaternion from_euler(float pitch, float yaw, float roll);
        static Matrix4f to_matrix(const Quaternion& q);
    };
} // namespace pogl
