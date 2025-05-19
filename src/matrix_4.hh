#pragma once
#include <array>

#include <ostream>

namespace pogl
{
    class Matrix4
    {
    public:
        Matrix4();

        static Matrix4 identity();

        void operator*=(const Matrix4& rhs);

        friend std::ostream& operator<<(std::ostream& os, const Matrix4& rhs);

    private:
        std::array<float, 16> data_;
    };
} // pogl