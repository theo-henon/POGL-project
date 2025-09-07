add_library(material STATIC
        material.hh
        uniform_material.hh uniform_material.cc
)
target_link_libraries(material PRIVATE math)