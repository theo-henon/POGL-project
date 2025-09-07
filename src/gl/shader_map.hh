#pragma once

#include "shader.hh"

#include <unordered_map>

namespace pogl
{
    class ShaderMap
    {
    public:
        explicit ShaderMap(const std::filesystem::path& dir_path);

        void load_from_directory(const std::filesystem::path& dir_path);
        bool has(const std::string& name);
        Shader& get(const std::string& name);

    private:
        std::unordered_map<std::string, std::unique_ptr<Shader>> shaders_;

        static ShaderType extension_to_type(const std::string& extension);
    };
} // namespace pogl
