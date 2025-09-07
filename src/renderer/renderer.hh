#pragma once
#include "gl/shader_map.hh"
#include "scene/scene.hh"

namespace pogl
{
    class Renderer
    {
    public:
        explicit Renderer(ShaderMap& shader_map);

        float get_aspect_ratio() const;
        void set_aspect_ratio(float aspect_ratio);
        void enable_backface_culling(bool value);
        void enable_zbuffer(bool value);
        void render_scene(const Scene& scene) const;

    private:
        Program program_;
        std::unique_ptr<MeshRenderer> mesh_renderer_;
        float aspect_ratio_;
    };
} // namespace pogl
