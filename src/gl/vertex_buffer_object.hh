#pragma once

#include "draw_usage.hh"
#include "geometry/vertex.hh"
#include "math/vector_3f.hh"

#include <vector>
#include <GL/glew.h>
#include <GL/glut.h>

namespace pogl
{
    class VertexBufferObject
    {
    public:
        VertexBufferObject();
        ~VertexBufferObject();

        GLuint get_id() const;
        void bind() const;
        void set_data(const std::vector<Vertex>& vertices, DrawUsage usage);

    private:
        GLuint id_;
    };
} // namespace pogl
