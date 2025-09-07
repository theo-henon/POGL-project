#include "element_buffer_object.hh"

namespace pogl
{
    ElementBufferObject::ElementBufferObject()
    {
        glGenBuffers(1, &id_);
    }

    ElementBufferObject::~ElementBufferObject()
    {
        glDeleteBuffers(GL_ELEMENT_ARRAY_BUFFER, &id_);
    }

    GLuint ElementBufferObject::get_id() const
    {
        return id_;
    }

    void ElementBufferObject::bind() const
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, id_);
    }

    void ElementBufferObject::set_data(const std::vector<unsigned>& indices, DrawUsage usage)
    {
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned), indices.data(),
                     static_cast<GLenum>(usage));
    }
} // namespace pogl