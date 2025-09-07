#pragma once

#include <GL/glew.h>
#include <GL/glut.h>

namespace pogl
{
    enum class DrawUsage
    {
        STATIC = GL_STATIC_DRAW,
        DYNAMIC = GL_DYNAMIC_DRAW,
        STREAM = GL_STREAM_DRAW
    };
} // namespace pogl
