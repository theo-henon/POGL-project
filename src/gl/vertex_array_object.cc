#include "vertex_array_object.hh"

#include "geometry/vertex.hh"

namespace pogl
{
    VertexArrayObject::VertexArrayObject()
    {
        glGenVertexArrays(1, &id_);
    }

    VertexArrayObject::~VertexArrayObject()
    {
        glDeleteVertexArrays(1, &id_);
    }

    void VertexArrayObject::bind() const
    {
        glBindVertexArray(id_);
    }

    void VertexArrayObject::attrib_mesh_pointers() const
    {
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                              reinterpret_cast<const void*>(offsetof(Vertex, position)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                              reinterpret_cast<const void*>(offsetof(Vertex, normal)));
        glEnableVertexAttribArray(2);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                              reinterpret_cast<const void*>(offsetof(Vertex, uv)));
    }

    // ReSharper disable once CppMemberFunctionMayBeStatic
    void VertexArrayObject::attrib_pointer(GLuint index, bool normalized) const
    {
        glVertexAttribPointer(index, 3, GL_FLOAT, normalized, 3 * sizeof(float), nullptr);
    }

    // ReSharper disable once CppMemberFunctionMayBeStatic
    void VertexArrayObject::enable_attrib(GLuint index) const
    {
        glEnableVertexAttribArray(index);
    }
} // namespace pogl