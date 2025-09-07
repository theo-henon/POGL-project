#pragma once
#include "light/light.hh"
#include "object/camera.hh"
#include "object/object.hh"

#include <vector>

namespace pogl
{
    class Scene
    {
    public:
        Scene();

        Camera* get_camera() const;
        void set_camera(Camera* camera);
        Object* get_object(size_t index) const;
        void add_object(Object* object);
        const std::vector<Object*>& get_objects() const;
        Light* get_light() const;
        void set_light(Light* light);

    private:
        std::vector<Object*> objects_;
        Light* light_;
        Camera* camera_;
    };
} // namespace pogl
