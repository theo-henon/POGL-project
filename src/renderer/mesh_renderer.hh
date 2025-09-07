#pragma once
#include "../geometry/mesh.hh"
#include "gl/element_buffer_object.hh"
#include "gl/program.hh"
#include "gl/vertex_array_object.hh"
#include "gl/vertex_buffer_object.hh"

namespace pogl
{
    class MeshRenderer
    {
    public:
        explicit MeshRenderer(const Program& program);

        void draw(const Mesh& mesh);

    private:
        const Program& program_;
        VertexArrayObject vao_;
        VertexBufferObject vbo_;
        ElementBufferObject ebo_;
    };
} // namespace pogl
