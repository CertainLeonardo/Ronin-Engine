#include "renderer/Shader.hpp"
#include "glad/gl.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <string>

Shader::Shader(const char* vertexPath, const char* fragmentPath)
{
    // Strings to store the source code of each shader
    std::string vertexCode;
    std::string fragmentCode;

    // File streams used to read the shader files
    std::ifstream vertexFile;
    std::ifstream fragmentFile;

    // Open the vertex and fragment shader files
    vertexFile.open(vertexPath);
    fragmentFile.open(fragmentPath);

    // String streams used to store the contents of each file
    std::stringstream vertexStream;
    std::stringstream fragmentStream;

    // Read the contents of each file into its corresponding string stream
    vertexStream << vertexFile.rdbuf();
    fragmentStream << fragmentFile.rdbuf();

    // Close the shader files after reading their contents
    vertexFile.close();
    fragmentFile.close();

    // Convert the string streams into regular strings
    vertexCode = vertexStream.str();
    fragmentCode = fragmentStream.str();
}
