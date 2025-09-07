#pragma once

#include "shader_type.hh"

#include <string>
#include <GL/glew.h>
#include <GL/glut.h>
#include <filesystem>

#define INFO_LOG_LENGTH 512

namespace pogl
{
    class Shader
    {
    public:
        explicit Shader(ShaderType type);
        Shader(ShaderType type, const std::filesystem::path& source_file);
        ~Shader();

        ShaderType get_type() const;
        GLuint get_id() const;
        const std::string& get_source() const;
        void set_source(const std::string& source);
        void compile();
        GLint get_status() const;
        const char* get_info_log() const;
        void log(std::ostream& os) const;

    private:
        ShaderType type_;
        GLuint id_;
        std::string source_;
        GLint status_{};
        char info_log_[INFO_LOG_LENGTH];
    };
} // namespace pogl