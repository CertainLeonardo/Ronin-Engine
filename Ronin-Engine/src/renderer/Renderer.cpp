#include "renderer/Renderer.hpp"
#include "renderer/Shader.hpp"
#include "glad/gl.h"
#include <memory>

std::unique_ptr<Shader> shader; // Unique pointer to Shader object

 // Create Vertex Buffer Object (VBO) and Vertex Array Object (VAO)
unsigned int VBO, VAO;

int initTriangle(); // Function to initialize triangle data

void Renderer::init()
{
    shader = std::make_unique<Shader>(
        "assets/shaders/triangle.vert",
        "assets/shaders/triangle.frag"
    );

    initTriangle();
}

int initTriangle()
{
    float vertices[] = 
    {
        // vertex 1
        -0.5f, -0.5f, 0.10f,
        // vertex 2
        0.5f, -0.5f, 0.0f,
        // vertex 3
        0.0f, 0.5f, 0.0f
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // Bind VAO
    glBindVertexArray(VAO);

    // Bind VBO and copy vertex data to buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // upload vertex data to GPU
    glBufferData(
        GL_ARRAY_BUFFER, 
        sizeof(vertices), 
        vertices, 
        GL_STATIC_DRAW
    );

    // Describe vertex data
    glVertexAttribPointer(
        0, 
        3, 
        GL_FLOAT, 
        GL_FALSE, 
        3 * sizeof(float), 
        (void*)0
    );
    glEnableVertexAttribArray(0);

    return 0;
}

void Renderer::renderTriangle()
{
    glUseProgram(shader->ID); // Use the shader program
    glBindVertexArray(VAO); // Bind the VAO for the triangle

    glDrawArrays(GL_TRIANGLES, 0, 3); // Draw the triangle
}