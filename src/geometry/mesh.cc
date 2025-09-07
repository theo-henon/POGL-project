#include "mesh.hh"

namespace pogl
{
    Mesh::Mesh(const std::vector<Vertex>& vertices)
        : vertices_(vertices)
    {}

    Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices)
        : vertices_(vertices)
        , indices_(indices)
    {}

    const std::vector<Vertex>& Mesh::get_vertices() const
    {
        return vertices_;
    }
    void Mesh::set_vertices(const std::vector<Vertex>& vertices)
    {
        vertices_ = vertices;
    }

    const std::vector<unsigned int>& Mesh::get_indices() const
    {
        return indices_;
    }

    void Mesh::set_indices(const std::vector<unsigned int>& indices)
    {
        indices_ = indices;
    }
} // namespace pogl