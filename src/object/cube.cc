#include "cube.hh"

namespace pogl
{
    Cube::Cube()
        : mesh_(
              // vertices
              { // Front face (+Z)
                Vertex({ -0.5f, -0.5f, 0.5f }, { 0, 0, 1 }, { 0, 0 }),
                Vertex({ 0.5f, -0.5f, 0.5f }, { 0, 0, 1 }, { 1, 0 }),
                Vertex({ 0.5f, 0.5f, 0.5f }, { 0, 0, 1 }, { 1, 1 }),
                Vertex({ -0.5f, 0.5f, 0.5f }, { 0, 0, 1 }, { 0, 1 }),

                // Back face (-Z)
                Vertex({ 0.5f, -0.5f, -0.5f }, { 0, 0, -1 }, { 0, 0 }),
                Vertex({ -0.5f, -0.5f, -0.5f }, { 0, 0, -1 }, { 1, 0 }),
                Vertex({ -0.5f, 0.5f, -0.5f }, { 0, 0, -1 }, { 1, 1 }),
                Vertex({ 0.5f, 0.5f, -0.5f }, { 0, 0, -1 }, { 0, 1 }),

                // Left face (-X)
                Vertex({ -0.5f, -0.5f, -0.5f }, { -1, 0, 0 }, { 0, 0 }),
                Vertex({ -0.5f, -0.5f, 0.5f }, { -1, 0, 0 }, { 1, 0 }),
                Vertex({ -0.5f, 0.5f, 0.5f }, { -1, 0, 0 }, { 1, 1 }),
                Vertex({ -0.5f, 0.5f, -0.5f }, { -1, 0, 0 }, { 0, 1 }),

                // Right face (+X)
                Vertex({ 0.5f, -0.5f, 0.5f }, { 1, 0, 0 }, { 0, 0 }),
                Vertex({ 0.5f, -0.5f, -0.5f }, { 1, 0, 0 }, { 1, 0 }),
                Vertex({ 0.5f, 0.5f, -0.5f }, { 1, 0, 0 }, { 1, 1 }),
                Vertex({ 0.5f, 0.5f, 0.5f }, { 1, 0, 0 }, { 0, 1 }),

                // Top face (+Y)
                Vertex({ -0.5f, 0.5f, 0.5f }, { 0, 1, 0 }, { 0, 0 }),
                Vertex({ 0.5f, 0.5f, 0.5f }, { 0, 1, 0 }, { 1, 0 }),
                Vertex({ 0.5f, 0.5f, -0.5f }, { 0, 1, 0 }, { 1, 1 }),
                Vertex({ -0.5f, 0.5f, -0.5f }, { 0, 1, 0 }, { 0, 1 }),

                // Bottom face (-Y)
                Vertex({ -0.5f, -0.5f, -0.5f }, { 0, -1, 0 }, { 0, 0 }),
                Vertex({ 0.5f, -0.5f, -0.5f }, { 0, -1, 0 }, { 1, 0 }),
                Vertex({ 0.5f, -0.5f, 0.5f }, { 0, -1, 0 }, { 1, 1 }),
                Vertex({ -0.5f, -0.5f, 0.5f }, { 0, -1, 0 }, { 0, 1 }) },
              // indices
              {
                  0,  1,  2,  2,  3,  0,
                  4,  5,  6,  6,  7,  4,
                  8,  9,  10, 10, 11, 8,
                  12, 13, 15, 15, 14, 13,
                  16, 17, 18, 18, 19, 16,
                  20, 21, 23, 23, 22, 21
              })
    {}

    Vector3f Cube::get_center() const
    {
        return { 0.f, 0.f, 0.f };
    }

    const Mesh& Cube::get_mesh() const
    {
        return mesh_;
    }
} // namespace pogl
