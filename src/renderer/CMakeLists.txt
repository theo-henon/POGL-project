add_library(renderer STATIC
        mesh_renderer.cc
        mesh_renderer.hh
        renderer.cc
        renderer.hh
)
target_link_libraries(renderer PRIVATE math geometry gl)