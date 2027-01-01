#include "renderer/Renderer.hpp"
#include "renderer/Shader.hpp"
#include "glad/gl.h"
#include <memory>

// Create a Shader object with automatic memory management
std::unique_ptr<Shader> shader;

// OpenGL buffer and array object IDs
unsigned int VBO, VAO;

// Function to initialize the triangle's vertex data
int initTriangle();

void Renderer::init()
{
    // Create and load the vertex and fragment shaders
    shader = std::make_unique<Shader>(
        "assets/shaders/triangle.vert",
        "assets/shaders/triangle.frag"
    );

    // Set up the triangle's vertex data and buffers
    initTriangle();
}

int initTriangle()
{
    // Define the position of each triangle vertex
    float vertices[] = 
    {
        // vertex 1
        -0.5f, -0.5f, 0.0f,

        // vertex 2
        0.5f, -0.5f, 0.0f,

        // vertex 3
        0.0f, 0.5f, 0.0f
    };

    // Generate a Vertex Array Object (VAO) and Vertex Buffer Object (VBO)
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // Bind the VAO to store the vertex attribute configuration
    glBindVertexArray(VAO);

    // Bind the VBO as the current vertex data buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // Upload the vertex data from the CPU to the GPU
    glBufferData(
        GL_ARRAY_BUFFER,    // Buffer type to update
        sizeof(vertices),   // Size of the data in bytes
        vertices,           // Pointer to the vertex data
        GL_STATIC_DRAW      // Data usage hint: modified once, used many times
    );

    // Describe how the vertex position data is arranged in the buffer
    glVertexAttribPointer(
        0,                  // Vertex attribute location
        3,                  // Number of components per vertex (x, y, z)
        GL_FLOAT,           // Data type of each component   
        GL_FALSE,           // Do not normalize the data
        3 * sizeof(float),  // Distance between consecutive vertices
        (void*)0            // Offset to the first component
    );

    // Enable vertex attribute location 0
    glEnableVertexAttribArray(0);

    return 0;
}

void Renderer::renderTriangle()
{
    // Activate the shader program
    glUseProgram(shader->ID);

    // Bind the VAO containing the triangle's vertex configuration
    glBindVertexArray(VAO);

    // Draw three vertices as a single triangle
    glDrawArrays(GL_TRIANGLES, 0, 3);
}
