#pragma once

#include <GL/glew.h>
#include <GL/glut.h>

namespace pogl
{
    class VertexArrayObject
    {
    public:
        VertexArrayObject();
        ~VertexArrayObject();

        void bind() const;
        void attrib_mesh_pointers() const;
        void attrib_pointer(GLuint index, bool normalized) const;
        void enable_attrib(GLuint index) const;

    private:
        GLuint id_;
    };
} // namespace pogl
