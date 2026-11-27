add_library(contentloading
    Shader.cpp
    ShaderProgram.cpp
    LoadContent.cpp
)

target_include_directories(contentloading
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(contentloading
    PUBLIC glad_gl_core_43
)