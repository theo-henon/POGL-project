#include "program.hh"

#include "../math/matrix_4f.hh"

namespace pogl
{
    Program::Program()
        : status_(1)
        , info_log_{}
    {
        id_ = glCreateProgram();
    }

    Program::~Program()
    {
        glDeleteProgram(id_);
    }

    GLuint Program::get_id() const
    {
        return id_;
    }

    void Program::attach_shader(const Shader& shader) const
    {
        glAttachShader(id_, shader.get_id());
    }

    void Program::link()
    {
        glLinkProgram(id_);
        glGetProgramiv(id_, GL_LINK_STATUS, &status_);
        glGetProgramInfoLog(id_, INFO_LOG_LENGTH, nullptr, info_log_);
    }

    GLint Program::get_status() const
    {
        return status_;
    }

    const char* Program::get_info_log() const
    {
        return info_log_;
    }

    void Program::log(std::ostream& os) const
    {
        const std::string info_log(info_log_);
        os << "Program with id " << id_ << " link status " << status_;
        if (info_log.empty())
        {
            os << '\n';
        }
        else
        {
            os << ": " << info_log;
        }
    }

    GLint Program::get_uniform_location(const std::string& name) const
    {
        return glGetUniformLocation(id_, name.c_str());
    }

    void Program::set_uniform_matrix4f(const std::string& name, const Matrix4f& matrix) const
    {
        glUniformMatrix4fv(get_uniform_location(name), 1, GL_TRUE, matrix.get_data_ptr());
    }

    void Program::set_uniform_vector3f(const std::string& name, const Vector3f& vector) const
    {
        glUniform3f(get_uniform_location(name), vector.x, vector.y, vector.z);
    }

    void Program::set_uniform_float(const std::string& name, float value) const
    {
        glUniform1f(get_uniform_location(name), value);
    }

    void Program::use() const
    {
        glUseProgram(id_);
    }
} // namespace pogl