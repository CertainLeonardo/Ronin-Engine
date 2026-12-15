RoninEngine CMake Configuration

This document explains the CMakeLists.txt configuration used to build and run RoninEngine.

Overview

The project uses CMake to configure and build a single executable named RoninEngine.

The current configuration:

• Requires CMake 3.20 or newer.
• Enables both C and C++.
• Uses C++23 and C11.
• Collects source files from the src/ directory.
• Compiles the GLAD OpenGL loader.
• Links GLFW and the Windows system libraries.
• Places the executable in bin/.
• Defines a run target that builds and launches the executable.

The GLFW paths and linked system libraries in this configuration target Windows.

1. CMake version and project declaration

cmake_minimum_required(VERSION 3.20)
project(RoninEngine LANGUAGES C CXX)

cmake_minimum_required sets the minimum supported CMake version to 3.20.

project names the project RoninEngine and enables the C and C++ languages. CMake uses these language settings to select the appropriate compilers and build rules.

2. Language standards

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

The C++ source files use the C++23 standard. The C source files use the C11 standard.

• CMAKE_CXX_STANDARD selects C++23.
• CMAKE_CXX_STANDARD_REQUIRED ON tells CMake that the requested standard is required.
• CMAKE_CXX_EXTENSIONS OFF disables compiler-specific C++ language extensions.
• CMAKE_C_STANDARD selects C11.
• CMAKE_C_STANDARD_REQUIRED ON makes C11 a required standard.

3. Project directories

set(SRC_DIR "${CMAKE_SOURCE_DIR}/src")
set(INCLUDE_DIR "${CMAKE_SOURCE_DIR}/include")

set(GLFW_DIR "${CMAKE_SOURCE_DIR}/libs/glfw-3.5.1.bin.WIN64")

These variables define important project paths.

|Variable     |Path                        |Purpose             |
|-------------|----------------------------|--------------------|
|`SRC_DIR`    |`src/`                      |Project source files|
|`INCLUDE_DIR`|`include/`                  |Project header files|
|`GLFW_DIR`   |`libs/glfw-3.5.1.bin.WIN64/`|GLFW distribution   |

CMAKE_SOURCE_DIR refers to the top-level directory containing the project’s main CMakeLists.txt.

The GLFW directory name indicates that this setup uses the GLFW 3.5.1 Windows 64-bit package.

4. Source file discovery

file(GLOB_RECURSE CPP_SOURCES CONFIGURE_DEPENDS
    "${SRC_DIR}/*.cpp"
)

file(GLOB_RECURSE C_SOURCES CONFIGURE_DEPENDS
    "${SRC_DIR}/*.c"
)

CMake searches recursively through src/ and collects files that match the patterns.

• CPP_SOURCES contains discovered .cpp files.
• C_SOURCES contains discovered .c files.
• GLOB_RECURSE searches subdirectories as well.
• CONFIGURE_DEPENDS asks CMake to check for changes to the globbed file list and regenerate the build system when needed.

This reduces the need to manually add every new source file to the executable. For larger projects, explicitly listing source files or maintaining source lists by module can offer more predictable build behavior.

Adding GLAD

list(APPEND C_SOURCES
    "${CMAKE_SOURCE_DIR}/libs/glad/src/gl.c"
)

The GLAD implementation file is added to the C source list. This ensures that the OpenGL function loader is compiled into the executable.

5. Executable target

add_executable(RoninEngine
    ${CPP_SOURCES}
    ${C_SOURCES}
)

add_executable creates the RoninEngine executable target from all discovered C++ and C source files, including GLAD’s gl.c.

Executable output directory

set_target_properties(RoninEngine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
)

This sets the executable output directory to the project’s bin/ folder.

The exact configuration-specific output location can also depend on the generator and any configuration-specific properties.

6. Include directories

target_include_directories(RoninEngine PRIVATE
    "${INCLUDE_DIR}"
    "${GLFW_DIR}/include"
)

These directories tell the compiler where to search for header files included by the project.

• The project’s own headers are available from include/.
• GLFW headers are available from the GLFW package’s include/ directory.
• PRIVATE means these include directories apply to RoninEngine itself. They are not propagated to other targets that might link against it.

For example, the project can include headers using paths relative to these include directories.

7. Compiler warnings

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

The warning flags depend on the compiler.

|Compiler                 |Options        |Purpose                               |
|-------------------------|---------------|--------------------------------------|
|MSVC                     |`/W4`          |Enables a high warning level          |
|Other supported compilers|`-Wall -Wextra`|Enables common and additional warnings|

These options help identify potential problems during compilation. They enable warnings, but they do not automatically treat warnings as errors.

8. GLFW and system libraries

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

The linker searches the specified GLFW library directory for the GLFW library.

The target links against:

|Library   |Role                                                                       |
|----------|---------------------------------------------------------------------------|
|`glfw3`   |GLFW library for window creation, input, and related platform functionality|
|`opengl32`|Windows OpenGL system library                                              |
|`gdi32`   |Windows Graphics Device Interface library                                  |
|`user32`  |Windows user interface and window management functions                     |
|`shell32` |Windows Shell API functions                                                |

The lib-static-ucrt directory indicates that this setup expects the GLFW static library variant associated with the Universal C Runtime.

The library files and architecture must match the selected compiler and build configuration. This configuration uses Windows-specific library names and will need changes for other operating systems.

9. Debug configuration

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(RoninEngine PRIVATE
        -g
    )
endif()

When CMAKE_BUILD_TYPE is exactly Debug, this adds the -g compiler option to produce debugging information with compilers that support that flag.

Build-system note: CMAKE_BUILD_TYPE is commonly used by single-configuration generators, such as Ninja and Makefiles. Visual Studio is a multi-configuration generator and selects Debug or Release at build time. For portable configuration-specific options, a generator expression such as $<$<CONFIG:Debug>:-g> can be used, with compiler-specific handling where needed. MSVC uses different debug-information options.

10. Run target

add_custom_target(run
    COMMAND $<TARGET_FILE:RoninEngine>
    DEPENDS RoninEngine
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    USES_TERMINAL
)

This creates a custom build target named run.

• COMMAND launches the built executable. $<TARGET_FILE:RoninEngine> resolves to the executable’s path.
• DEPENDS RoninEngine ensures that the executable is built before the command runs.
• WORKING_DIRECTORY sets the program’s working directory to the project root.
• USES_TERMINAL allows the command to use the terminal directly, which is useful for interactive console input and output.

Because the working directory is the project root, relative file paths used by the application are resolved from that directory.

11. Expected project layout

The paths in this configuration expect a project layout similar to:

RoninEngine/
├── CMakeLists.txt
├── src/
│   ├── main.cpp
│   └── ... other .cpp and .c files
├── include/
│   └── ... project headers
├── libs/
│   ├── glfw-3.5.1.bin.WIN64/
│   │   ├── include/
│   │   └── lib-static-ucrt/
│   └── glad/
│       └── src/
│           └── gl.c
└── bin/

The bin/ directory is the configured runtime output directory. CMake does not require every directory shown above to exist before configuration, but the referenced dependencies and source files must be present for a successful build.

12. Configure, build, and run

Run these commands from the project root in a terminal with CMake and a compatible C/C++ compiler available.

Configure with a single-configuration generator

cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug

This creates or updates the build directory and configures a Debug build.

Build the executable

cmake --build build

Run through the custom target

cmake --build build --target run

The run target builds RoninEngine first, then launches it from the project root.

Visual Studio generator

For a multi-configuration generator such as Visual Studio, configuration is selected during the build:

cmake -S . -B build
cmake --build build --config Debug
cmake --build build --config Debug --target run

13. Configuration summary

|Setting                 |Current value              |
|------------------------|---------------------------|
|Minimum CMake version   |3.20                       |
|Project name            |`RoninEngine`              |
|Enabled languages       |C and C++                  |
|C++ standard            |C++23                      |
|C standard              |C11                        |
|Source directory        |`src/`                     |
|Header directory        |`include/`                 |
|GLFW package            |GLFW 3.5.1 Windows 64-bit  |
|OpenGL loader           |GLAD (`libs/glad/src/gl.c`)|
|Executable target       |`RoninEngine`              |
|Runtime output directory|`bin/`                     |
|Warning flags           |`/W4` or `-Wall -Wextra`   |
|Custom target           |`run`                      |

Notes

• This CMake configuration is currently Windows-oriented because it references a Windows GLFW package and links Windows system libraries.
• The compiler, GLFW library, and target architecture must be compatible.
• GLOB_RECURSE with CONFIGURE_DEPENDS is convenient, but explicit source lists can make large projects easier to manage.
• The Debug block uses -g, which is not the MSVC debug-information option. Consider making debug flags compiler-specific if you plan to use Visual Studio.
• The documentation describes the configuration as written. It does not imply that every dependency is installed or that the project has been built successfully.