# CMakeList.txt : CMake project for TonyGL, include source and define
# project specific logic here.
#
# LLM: cmake script to include glfw
include(FetchContent)

set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(glfw)

#LLM: also add cmake script to add glad
FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG v2.0.8
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(glad)
include("${glad_SOURCE_DIR}/cmake/GladConfig.cmake")

glad_add_library(glad_gl_core_43 REPRODUCIBLE API gl:core=4.3)


FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm
    GIT_TAG 1.0.3
)
FetchContent_MakeAvailable(glm)

add_subdirectory(Rendering)
add_subdirectory(ContentLoading)
add_executable(TonyGL "TonyGL.cpp" "TonyGL.h")
target_link_libraries(TonyGL PRIVATE glfw glad_gl_core_43 glm::glm contentloading rendering)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET TonyGL PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.

#part LLM: custom target to copy resources to output
add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -E remove_directory
        "$<TARGET_FILE_DIR:TonyGL>/Resources"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/Resources"
        "$<TARGET_FILE_DIR:TonyGL>/Resources"
    COMMENT "Copying Resources to output directory..."
    VERBATIM
)

add_dependencies(TonyGL copy_assets)