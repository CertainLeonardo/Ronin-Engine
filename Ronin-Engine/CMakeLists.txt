
cmake_minimum_required(VERSION 3.20)

project(RoninEngine LANGUAGES C CXX)

# ==========================================
# C++ Standard
# ==========================================

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# ==========================================
# Directories
# ==========================================

set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")
set(INCLUDE_DIR "${CMAKE_SOURCE_DIR}/include")

set(GLFW_DIR "${CMAKE_SOURCE_DIR}/libs/glfw-3.5.1.bin.WIN64")

# ==========================================
# Source Discovery
# ==========================================

file(GLOB_RECURSE CPP_SOURCES CONFIGURE_DEPENDS
    "${SRC_DIR}/*.cpp"
)

file(GLOB_RECURSE C_SOURCES CONFIGURE_DEPENDS
    "${SRC_DIR}/*.c"
)

# Add GLAD
list(APPEND C_SOURCES
    "${CMAKE_SOURCE_DIR}/libs/glad/src/gl.c"
)

# ==========================================
# Executable
# ==========================================

add_executable(RoninEngine
    ${CPP_SOURCES}
    ${C_SOURCES}
)

# ==========================================
# Asset Copying
# ==========================================

file(COPY "${CMAKE_SOURCE_DIR}/assets"
     DESTINATION "${CMAKE_SOURCE_DIR}/bin")

set_target_properties(RoninEngine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
)

set_target_properties(RoninEngine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
)

# ==========================================
# Include Directories
# ==========================================

target_include_directories(RoninEngine PRIVATE
    "${INCLUDE_DIR}"
    "${GLFW_DIR}/include"
)

# ==========================================
# Compiler Flags
# ==========================================

if(MSVC)
    target_compile_options(RoninEngine PRIVATE
        /W4
    )
else()
    target_compile_options(RoninEngine PRIVATE
        -Wall
        -Wextra
    )
endif()

# ==========================================
# GLFW
# ==========================================

target_link_directories(RoninEngine PRIVATE
    "${GLFW_DIR}/lib-static-ucrt"
)

target_link_libraries(RoninEngine PRIVATE
    glfw3
    opengl32
    gdi32
    user32
    shell32
)

# ==========================================
# Debug Configuration
# ==========================================

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(RoninEngine PRIVATE
        -g
    )
endif()

# ==========================================
# Run Target
# ==========================================

add_custom_target(run
    COMMAND $<TARGET_FILE:RoninEngine>
    DEPENDS RoninEngine
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    USES_TERMINAL
)
