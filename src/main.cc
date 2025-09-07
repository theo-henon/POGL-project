#include <GL/glew.h>
#include <GL/glut.h>

#include <iostream>
#include <cmath>

#include "object/camera.hh"
#include "math/vector_3f.hh"
#include "gl/shader.hh"
#include "gl/shader_map.hh"
#include "light/point_light.hh"
#include "material/uniform_material.hh"
#include "object/cube.hh"
#include "object/triangle.hh"
#include "renderer/renderer.hh"
#include "scene/scene.hh"

static int WINDOW_WIDTH = 1024, WINDOW_HEIGHT = 768;
static pogl::Scene scene;
static pogl::Renderer* renderer_ptr = nullptr;
static float camera_angle = 0.f;
static float light_angle = 0.1f;
static constexpr float CAMERA_RADIUS = 3.f;
static constexpr float LIGHT_RADIUS = 1.f;
static constexpr float LIGHT_Y = 1.f;

static void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Rotation du cube
    pogl::Object* cube = scene.get_object(0);
    // cube->set_rotation(cube->get_rotation() + pogl::Vector3f(0.f, 0.01f, 0.f));
    // cube->set_position(cube->get_position() + pogl::Vector3f(0.f, 1e-2f, 0.f));

    pogl::Camera* camera = scene.get_camera();
    camera_angle += 0.02f; // Camera rotation speed
    float camera_x = CAMERA_RADIUS * std::cosf(camera_angle);
    float camera_z = CAMERA_RADIUS * std::sinf(camera_angle);
    camera->set_eye({ camera_x, 0.f, camera_z });
    camera->set_center(cube->get_position());

    pogl::Light* light = scene.get_light();
    light_angle += 0.02f; // Light rotation speed
    float light_x = LIGHT_RADIUS * std::cosf(light_angle);
    float light_z = LIGHT_RADIUS * std::sinf(light_angle);
    light->set_position({ light_x, LIGHT_Y, light_z });

    // Rendu
    renderer_ptr->set_aspect_ratio(static_cast<float>(WINDOW_WIDTH) / static_cast<float>(WINDOW_HEIGHT));
    renderer_ptr->render_scene(scene);
    glutSwapBuffers();
}

static void reshape(int width, int height)
{
    WINDOW_WIDTH = width;
    WINDOW_HEIGHT = height;

    glViewport(0, 0, width, height);
}

static void idle()
{
    glutPostRedisplay();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(10, 10);
    glutCreateWindow("POGL - Project");
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutIdleFunc(idle);

    GLenum err = glewInit();
    if (err != GLEW_OK)
    {
        std::exit(EXIT_FAILURE);
    }

    // Load shaders
    pogl::ShaderMap shader_map("./shaders");

    // Init scene
    pogl::Cube cube;
    pogl::UniformMaterial material(0.8f, 0.1f, 100.f);
    cube.set_material(&material);
    cube.set_position({ 0.f, 0.8f, 0.f });
    scene.add_object(&cube);

    // Camera
    pogl::Camera camera(cube.get_position(), { -CAMERA_RADIUS, 0.f, 0.f }, { 0.f, 1.f, 0.f });
    scene.set_camera(&camera);

    // Light
    pogl::PointLight light({ -10.f, LIGHT_Y, -10.f }, { 1.f, 1.f, 1.f });
    scene.set_light(&light);

    // Init renderer
    renderer_ptr = new pogl::Renderer(shader_map);
    renderer_ptr->enable_backface_culling(false);
    renderer_ptr->enable_zbuffer(true);

    glutMainLoop();

    delete renderer_ptr;
    return 0;
}