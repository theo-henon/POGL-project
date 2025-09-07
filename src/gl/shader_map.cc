#include "shader_map.hh"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace pogl
{
    ShaderMap::ShaderMap(const std::filesystem::path& dir_path)
    {
        load_from_directory(dir_path);
    }

    void ShaderMap::load_from_directory(const std::filesystem::path& dir_path)
    {
        if (!std::filesystem::exists(dir_path) || !std::filesystem::is_directory(dir_path))
        {
            throw std::runtime_error("Shader directory does not exist: " + dir_path.string());
        }

        for (const auto& entry : std::filesystem::directory_iterator(dir_path))
        {
            if (!entry.is_regular_file())
                continue;

            auto path = entry.path();
            auto ext = path.extension().string();
            ShaderType type = extension_to_type(ext);
            auto shader = std::make_unique<Shader>(type, path);

            std::cout << "Compiling shader " << path.filename() << '\n';
            shader->compile();
            if (shader->get_status() == 0)
            {
                shader->log(std::cerr);
                continue;
            }

            shaders_[path.filename().string()] = std::move(shader);
        }
    }

    bool ShaderMap::has(const std::string& name)
    {
        return shaders_.find(name) != shaders_.end();
    }

    Shader& ShaderMap::get(const std::string& name)
    {
        const auto it = shaders_.find(name);
        if (it == shaders_.end())
        {
            throw std::runtime_error("Shader not found: " + name);
        }
        return *(it->second);
    }

    ShaderType ShaderMap::extension_to_type(const std::string& extension)
    {
        if (extension == ".vert")
        {
            return ShaderType::VERTEX;
        }
        if (extension == ".frag")
        {
            return ShaderType::FRAGMENT;
        }
        if (extension == ".geom")
        {
            return ShaderType::GEOMETRY;
        }
        if (extension == ".comp")
        {
            return ShaderType::COMPUTE;
        }
        if (extension == ".tesc")
        {
            return ShaderType::TESS_CTRL;
        }
        if (extension == ".tese")
        {
            return ShaderType::TESS_EVAL;
        }

        throw std::runtime_error("Unknown shader extension: " + extension);
    }
} // namespace pogl
