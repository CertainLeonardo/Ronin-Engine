
#include "renderer/Shader.hpp"
#include "glad/gl.h"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

// Reads a GLSL file and compiles it into an OpenGL shader object.
// 'type' determines whether we're compiling a vertex or fragment shader.
unsigned int compileShader(const char* path, unsigned int type)
{
    // Open the GLSL file using its file path.
    std::ifstream file(path);

    // Stop if the file couldn't be opened.
    if (!file)
        throw std::runtime_error("Could not open shader file.");

    // Read the entire file into a string.
    // rdbuf() gives us access to the file's contents.
    std::stringstream buffer;
    buffer << file.rdbuf();

    // Convert the stringstream contents into a regular string.
    // This string now contains our GLSL source code.
    std::string source = buffer.str();

    // Create an empty shader object on the OpenGL side.
    // The type specifies which shader stage we're creating.
    unsigned int shader = glCreateShader(type);

    // Convert our C++ string into a C-style string.
    // OpenGL's glShaderSource() expects a pointer to character data.
    const char* text = source.c_str();

    // Give OpenGL the source code.
    // shader: The shader object receiving the source.
    // 1: We're supplying one source string.
    // &text: A pointer to our source string.
    // nullptr: OpenGL will determine the string length itself.
    glShaderSource(shader, 1, &text, nullptr);

    // Ask the OpenGL driver to compile the supplied GLSL source.
    glCompileShader(shader);

    // Check whether the compilation succeeded.
    // GL_COMPILE_STATUS tells OpenGL which property we want to retrieve.
    // success receives the result.
    int success = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    // Stop if the shader failed to compile.
    if (!success)
        throw std::runtime_error("Shader compilation failed.");

    // Return the shader object's ID so we can use it later.
    return shader;
}

// Creates an OpenGL shader program using a vertex and fragment shader.
Shader::Shader(const char* vertexPath, const char* fragmentPath)
{
    // Compile the vertex shader from its GLSL file.
    unsigned int vertex = compileShader(vertexPath, GL_VERTEX_SHADER);

    // Compile the fragment shader from its GLSL file.
    unsigned int fragment = compileShader(fragmentPath, GL_FRAGMENT_SHADER);

    // Create an empty shader program.
    // This program will combine our compiled shader stages.
    ID = glCreateProgram();

    // Attach both compiled shaders to the program.
    glAttachShader(ID, vertex);
    glAttachShader(ID, fragment);

    // Link the attached shaders together.
    // This checks whether the shader stages can work together
    // as one graphics program.
    glLinkProgram(ID);

    // Check whether the linking process succeeded.
    int success = 0;
    glGetProgramiv(ID, GL_LINK_STATUS, &success);

    // The individual shader objects are no longer needed.
    // Their compiled code is retained by the linked program.
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    // Stop if the program failed to link.
    if (!success)
        throw std::runtime_error("Shader program failed to link.");
}
