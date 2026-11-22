
cmake_minimum_required(VERSION 3.16)

cmake_policy(SET CMP0091 NEW)
set(CMAKE_MSVC_RUNTIME_LIBRARY
    "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")

project(Game LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# OpenGL
find_package(OpenGL REQUIRED)

# GLFW
find_path(GLFW_INCLUDE_DIR
    NAMES GLFW/glfw3.h
    PATHS
        "${CMAKE_SOURCE_DIR}/dev"
        "${CMAKE_SOURCE_DIR}/dev/include"
    NO_DEFAULT_PATH
)

find_library(GLFW_LIBRARY
    NAMES glfw3
    PATHS "${CMAKE_SOURCE_DIR}/dev/lib-vc2026"
    NO_DEFAULT_PATH
)

find_file(GLFW_DLL
    NAMES glfw3.dll
    PATHS "${CMAKE_SOURCE_DIR}/dev/lib-vc2026"
    NO_DEFAULT_PATH
)

if(NOT GLFW_INCLUDE_DIR OR NOT GLFW_LIBRARY OR NOT GLFW_DLL)
    message(FATAL_ERROR
        "GLFW dependencies not found. Check dev/ and dev/lib-vc2026/"
    )
endif()

add_library(glfw SHARED IMPORTED GLOBAL)

set_target_properties(glfw PROPERTIES
    IMPORTED_IMPLIB "${GLFW_LIBRARY}"
    IMPORTED_LOCATION "${GLFW_DLL}"
    INTERFACE_INCLUDE_DIRECTORIES "${GLFW_INCLUDE_DIR}"
)

# Engine source files
file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/engine/*.cpp"
)

# Exclude generated/build directories
list(FILTER ENGINE_SOURCES EXCLUDE
    REGEX "/(build|out|\\.vs|CMakeFiles)/"
)

# ImGui source files
set(IMGUI_SOURCES
    "${CMAKE_SOURCE_DIR}/imgui/imgui.cpp"
    "${CMAKE_SOURCE_DIR}/imgui/imgui_draw.cpp"
    "${CMAKE_SOURCE_DIR}/imgui/imgui_tables.cpp"
    "${CMAKE_SOURCE_DIR}/imgui/imgui_widgets.cpp"
    "${CMAKE_SOURCE_DIR}/imgui/backends/imgui_impl_glfw.cpp"
    "${CMAKE_SOURCE_DIR}/imgui/backends/imgui_impl_opengl3.cpp"
)

# GLAD
set(GLAD_SOURCE
    "${CMAKE_SOURCE_DIR}/engine/core/glad.c"
)

# Executable
add_executable(Game
    ${ENGINE_SOURCES}
    ${IMGUI_SOURCES}
    ${GLAD_SOURCE}
)

# Include directories
target_include_directories(Game PRIVATE
    "${CMAKE_SOURCE_DIR}/engine"
    "${CMAKE_SOURCE_DIR}/engine/core"
    "${CMAKE_SOURCE_DIR}/engine/assets"
    "${CMAKE_SOURCE_DIR}/engine/assets/Manager"
    "${CMAKE_SOURCE_DIR}/engine/assets/System"
    "${CMAKE_SOURCE_DIR}/engine/ECS"
    "${CMAKE_SOURCE_DIR}/engine/ECS/Component"
    "${CMAKE_SOURCE_DIR}/engine/feature"
    
    "${CMAKE_SOURCE_DIR}/engine/physics"
    "${CMAKE_SOURCE_DIR}/engine/physics/Components"

     "${CMAKE_SOURCE_DIR}/engine/renderer"
    "${CMAKE_SOURCE_DIR}/engine/renderer/Grid"
    "${CMAKE_SOURCE_DIR}/engine/renderer/Mesh"
    "${CMAKE_SOURCE_DIR}/engine/renderer/Objloader"
    "${CMAKE_SOURCE_DIR}/engine/renderer/Opengl"
    "${CMAKE_SOURCE_DIR}/engine/renderer/Opengl/renderer"
    "${CMAKE_SOURCE_DIR}/engine/renderer/Opengl/resource"
    "${CMAKE_SOURCE_DIR}/engine/renderer/Opengl"
    "${CMAKE_SOURCE_DIR}/engine/renderer/Texture"
    "${CMAKE_SOURCE_DIR}/engine/scene"
    "${CMAKE_SOURCE_DIR}/engine/ui"
    "${CMAKE_SOURCE_DIR}/engine/ui/panel"


    "${CMAKE_SOURCE_DIR}/dev"
    "${CMAKE_SOURCE_DIR}/dev/Glad"
    "${CMAKE_SOURCE_DIR}/dev/glm"
    "${GLFW_INCLUDE_DIR}"

    "${CMAKE_SOURCE_DIR}/imgui"
    "${CMAKE_SOURCE_DIR}/imgui/backends"
)

# Link libraries
target_link_libraries(Game PRIVATE
    OpenGL::GL
    glfw
)

# Copy GLFW DLL beside executable
add_custom_command(TARGET Game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${GLFW_DLL}"
        "$<TARGET_FILE_DIR:Game>"
)

# Copy Resources beside executable
add_custom_command(TARGET Game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Resources"
        "$<TARGET_FILE_DIR:Game>/Resources"
)

# Visual Studio debugger working directory
set_property(TARGET Game PROPERTY
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:Game>"
)
