#include "renderer.hh"

#include <iostream>

namespace pogl
{
    Renderer::Renderer(ShaderMap& shader_map)
    {
        program_.attach_shader(shader_map.get("mvp.vert"));
        program_.attach_shader(shader_map.get("wood.frag"));
        program_.link();

        mesh_renderer_ = std::make_unique<MeshRenderer>(program_);
    }

    float Renderer::get_aspect_ratio() const
    {
        return aspect_ratio_;
    }

    void Renderer::set_aspect_ratio(float aspect_ratio)
    {
        aspect_ratio_ = aspect_ratio;
    }

    void Renderer::enable_backface_culling(bool value)
    {
        if (value)
        {
            glEnable(GL_CULL_FACE);
            glCullFace(GL_BACK);
            glFrontFace(GL_CCW);
        }
        else
        {
            glDisable(GL_CULL_FACE);
        }
    }

    void Renderer::enable_zbuffer(bool value)
    {
        if (value)
        {
            glEnable(GL_DEPTH_TEST);
            glDepthFunc(GL_LESS);
        }
        else
        {
            glDisable(GL_DEPTH_TEST);
        }
    }

    void Renderer::render_scene(const Scene& scene) const
    {
        const Camera* camera = scene.get_camera();
        const Matrix4f view = camera->view_matrix();
        const Matrix4f projection = camera->projection_matrix(aspect_ratio_);

        const Light* light = scene.get_light();

        for (const auto* obj : scene.get_objects())
        {
            const Matrix4f model = obj->model_matrix();
            const Material* material = obj->get_material();

            program_.use();
            program_.set_uniform_matrix4f("u_model", model);
            program_.set_uniform_matrix4f("u_view", view);
            program_.set_uniform_matrix4f("u_proj", projection);
            program_.set_uniform_vector3f("u_color", { 0.2f, 0.8f, 1.0f });
            program_.set_uniform_vector3f("u_camera_pos", camera->get_eye());
            program_.set_uniform_vector3f("u_light_pos", light->get_position());
            program_.set_uniform_vector3f("u_light_color", light->get_color());
            program_.set_uniform_vector3f("u_ambient_color", { 0.2f, 0.2f, 0.2f });
            program_.set_uniform_float("u_material_diffusion", material->get_diffusion({}));
            program_.set_uniform_float("u_material_specular", material->get_specular({}));
            program_.set_uniform_float("u_material_shininess", material->get_shininess({}));

            mesh_renderer_->draw(obj->get_mesh());
        }
    }
} // namespace pogl