#pragma once
#include "vertex.hh"
#include "math/vector_3f.hh"

#include <vector>

namespace pogl
{
    class Mesh
    {
    public:
        explicit Mesh(const std::vector<Vertex>& vertices);
        Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned>& indices);

        const std::vector<Vertex>& get_vertices() const;
        void set_vertices(const std::vector<Vertex>& vertices);
        const std::vector<unsigned int>& get_indices() const;
        void set_indices(const std::vector<unsigned int>& indices);

    private:
        std::vector<Vertex> vertices_;
        std::vector<unsigned> indices_;
    };
} // namespace pogl
