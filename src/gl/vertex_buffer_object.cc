#include "vertex_buffer_object.hh"

#include "geometry/vertex.hh"

#include <vector>

namespace pogl
{
    VertexBufferObject::VertexBufferObject()
    {
        glGenBuffers(1, &id_);
    }

    VertexBufferObject::~VertexBufferObject()
    {
        glDeleteBuffers(GL_ARRAY_BUFFER, &id_);
    }

    GLuint VertexBufferObject::get_id() const
    {
        return id_;
    }

    void VertexBufferObject::bind() const
    {
        glBindBuffer(GL_ARRAY_BUFFER, id_);
    }

    // ReSharper disable once CppMemberFunctionMayBeStatic
    void VertexBufferObject::set_data(const std::vector<Vertex>& vertices, DrawUsage usage)
    {
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), static_cast<GLenum>(usage));
    }
} // namespace pogl