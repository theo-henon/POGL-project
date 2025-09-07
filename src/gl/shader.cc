#include "shader.hh"

#include <fstream>

namespace pogl
{
    Shader::Shader(ShaderType type)
        : type_(type)
        , status_(1)
        , info_log_{}
    {
        id_ = glCreateShader(static_cast<GLenum>(type));
    }

    Shader::Shader(ShaderType type, const std::filesystem::path& source_file)
        : type_(type)
        , status_(1)
        , info_log_{}
    {
        std::ifstream file(source_file);
        if (!file.is_open())
        {
            throw std::runtime_error("Failed to open shader file: " + source_file.string());
        }

        std::stringstream buffer;
        buffer << file.rdbuf();

        id_ = glCreateShader(static_cast<GLenum>(type));
        set_source(buffer.str());
    }

    Shader::~Shader()
    {
        glDeleteShader(id_);
    }

    ShaderType Shader::get_type() const
    {
        return type_;
    }

    GLuint Shader::get_id() const
    {
        return id_;
    }

    const std::string& Shader::get_source() const
    {
        return source_;
    }

    void Shader::set_source(const std::string& source)
    {
        source_ = source;
        const char* src_c_str = source_.c_str();
        glShaderSource(id_, 1, &src_c_str, nullptr);
    }

    void Shader::compile()
    {
        glCompileShader(id_);
        glGetShaderiv(id_, GL_COMPILE_STATUS, &status_);
        glGetShaderInfoLog(id_, INFO_LOG_LENGTH, nullptr, info_log_);
    }

    GLint Shader::get_status() const
    {
        return status_;
    }

    const char* Shader::get_info_log() const
    {
        return info_log_;
    }

    void Shader::log(std::ostream& os) const
    {
        const std::string info_log(info_log_);
        os << "Shader with id " << id_ << " compilation status " << status_;
        if (info_log.empty())
        {
            os << '\n';
        }
        else
        {
            os << ": " << info_log;
        }
    }
} // namespace pogl