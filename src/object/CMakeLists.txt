add_library(object STATIC
        object.hh object.cc
        triangle.cc
        triangle.hh
        camera.hh
        camera.cc
        cube.cc
        cube.hh
)
target_link_libraries(object PRIVATE math)