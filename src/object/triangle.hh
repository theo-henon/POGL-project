#pragma once
#include "object.hh"

namespace pogl
{
    class Triangle : public Object
    {
    public:
        Triangle();
        ~Triangle() override = default;

        const Mesh& get_mesh() const override;

    private:
        Mesh mesh_;
    };
} // namespace pogl
