#include "renderer/Shader.hpp"
#include "glad/gl.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <string>

Shader::Shader(const char* vertexPath, const char* fragmentPath)
{
    std::string vertexCode;
    std::string fragmentCode;

    std::ifstream vertexFile;
    std::ifstream fragmentFile;

    vertexFile.open(vertexPath);
    fragmentFile.open(fragmentPath);

    std::stringstream vertexStream;
    std::stringstream fragmentStream;

    vertexStream << vertexFile.rdbuf();
    fragmentStream << fragmentFile.rdbuf();

    vertexFile.close();
    fragmentFile.close();

    vertexCode = vertexStream.str();
    fragmentCode = fragmentStream.str();
}