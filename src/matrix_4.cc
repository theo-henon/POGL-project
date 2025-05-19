#include "matrix_4.hh"

namespace pogl
{
    Matrix4::Matrix4()
        : data_()
    {
        data_.fill(0.f);
    }

    Matrix4 Matrix4::identity()
    {
        Matrix4 result;
        for (size_t i = 0; i < 4; ++i)
        {
            for (size_t j = 0; j < 4; ++j)
            {
                if (i == j)
                {
                    result.data_[i * 4 + j] = 1.f;
                }
            }
        }
        return result;
    }

    void Matrix4::operator*=(const Matrix4& rhs)
    {
        for (size_t i = 0; i < 4; ++i)
        {
            for (size_t j = 0; j < 4; ++j)
            {
                float sum = 0.f;
                for (size_t k = 0; k < 4; ++k)
                {
                    sum += data_[i * 4 + k] * rhs.data_[k * 4 + j];
                }
                data_[i * 4 + j] = sum;
            }
        }
    }

    std::ostream& operator<<(std::ostream& os, const Matrix4& rhs)
    {
        for (size_t i = 0; i < 4; ++i)
        {
            for (size_t j = 0; j < 4; ++j)
            {
                os << rhs.data_[i * 4 + j] << " ";
            }
            os << '\n';
        }
        return os;
    }
} // pogl