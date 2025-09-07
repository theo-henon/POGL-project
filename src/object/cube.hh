#pragma once
#include "object.hh"

namespace pogl
{
    class Cube : public Object
    {
    public:
        Cube();
        ~Cube() override = default;

        Vector3f get_center() const override;
        const Mesh& get_mesh() const override;

    private:
        Mesh mesh_;
    };
} // namespace pogl
