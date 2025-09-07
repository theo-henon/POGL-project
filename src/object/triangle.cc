#include "triangle.hh"

namespace pogl
{
    Triangle::Triangle()
        : mesh_({ Vertex({ 1.f, 0.f, 0.f }), Vertex({ 0.f, 1.f, 0.f }), Vertex({ -1.f, 0.f, 0.f }) })
    {}

    const Mesh& Triangle::get_mesh() const
    {
        return mesh_;
    }
} // namespace pogl