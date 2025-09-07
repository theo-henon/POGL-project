add_subdirectory(math)
add_subdirectory(geometry)
add_subdirectory(gl)
add_subdirectory(renderer)
add_subdirectory(object)
add_subdirectory(light)
add_subdirectory(material)
add_subdirectory(scene)

target_sources(${PROJECT_NAME} PRIVATE
        main.cc
)
target_link_libraries(${PROJECT_NAME} PUBLIC
        OpenGL::GL
        GLUT::GLUT
        GLEW::glew
        PRIVATE
        math
        geometry
        gl
        renderer
        object
        light
        material
        scene
)
