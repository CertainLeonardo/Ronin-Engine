#pragma once

#include <string>

class Shader
{
public:
    Shader(const char* vertexPath, const char* fragmentPath);

    unsigned int ID; // Shader program ID
};