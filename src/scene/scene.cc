#include "scene.hh"

namespace pogl
{
    Scene::Scene()
        : light_(nullptr)
        , camera_(nullptr)
    {}

    Camera* Scene::get_camera() const
    {
        return camera_;
    }

    void Scene::set_camera(Camera* camera)
    {
        camera_ = camera;
    }

    Object* Scene::get_object(size_t index) const
    {
        return objects_.at(index);
    }

    void Scene::add_object(Object* object)
    {
        objects_.push_back(object);
    }

    const std::vector<Object*>& Scene::get_objects() const
    {
        return objects_;
    }

    Light* Scene::get_light() const
    {
        return light_;
    }

    void Scene::set_light(Light* light)
    {
        light_ = light;
    }
} // namespace pogl