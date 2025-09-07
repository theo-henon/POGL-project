#pragma once

#include <string>
#include <GL/glew.h>
#include <GL/glut.h>

#include "shader.hh"
#include "../math/vector_3f.hh"

namespace pogl
{
    class Matrix4f;
    class Program
    {
    public:
        Program();
        ~Program();

        GLuint get_id() const;
        void attach_shader(const Shader& shader) const;
        void link();
        GLint get_status() const;
        const char* get_info_log() const;
        void log(std::ostream& os) const;
        GLint get_uniform_location(const std::string& name) const;
        void set_uniform_matrix4f(const std::string& name, const Matrix4f& matrix) const;
        void set_uniform_vector3f(const std::string& name, const Vector3f& vector) const;
        void set_uniform_float(const std::string& name, float value) const;
        void use() const;

    private:
        GLuint id_;
        GLint status_;
        char info_log_[INFO_LOG_LENGTH];
    };
} // namespace pogl