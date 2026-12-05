add_library(rendering
    Camera.cpp
    TerrainMesh.cpp
    Water.cpp
    MeshHelper.cpp
)

target_include_directories(rendering
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(rendering
    PUBLIC glad_gl_core_43 glm::glm
)
