#pragma once
#include "draw_usage.hh"

#include <vector>
#include <GL/glew.h>
#include <GL/glut.h>

namespace pogl
{
    class ElementBufferObject
    {
    public:
        ElementBufferObject();
        ~ElementBufferObject();

        GLuint get_id() const;
        void bind() const;
        void set_data(const std::vector<unsigned>& indices, DrawUsage usage);

    private:
        GLuint id_;
    };
} // namespace pogl
