add_library(gl STATIC
        shader.hh shader.cc
        program.hh program.cc
        shader_type.hh
        shader_map.cc
        shader_map.hh
        vertex_buffer_object.cc
        vertex_buffer_object.hh
        draw_usage.hh
        vertex_array_object.cc
        vertex_array_object.hh
        element_buffer_object.cc
        element_buffer_object.hh
)
target_link_libraries(gl PRIVATE math)