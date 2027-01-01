#include <iostream>

// OpenGL function loader
#include "glad/gl.h"

// Window creation and input handling
#include "GLFW/glfw3.h"

// Custom renderer class
#include "renderer/Renderer.hpp"

int main()
{
    std::cout << "Starting Ronin Engine...\n";

    // Initialize GLFW, which manages windows and OpenGL contexts
    if (!glfwInit())
    {
        std::cerr << "GLFW initialization failed\n";
        return 1;
    }

    // Request an OpenGL 3.3 context using the Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create the application window
    GLFWwindow* window = glfwCreateWindow(
        1280, 720, "Ronin Engine", nullptr, nullptr
    );

    // Check whether the window was successfully created
    if (!window)
    {
        std::cerr << "Window creation failed\n";
        glfwTerminate();
        return 1;
    }

    // Make the window's OpenGL context current on this thread
    glfwMakeContextCurrent(window);

    // Load OpenGL function pointers using GLAD and GLFW
    if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(glfwGetProcAddress)))
    {
        std::cerr << "GLAD initialization failed\n";

        // Clean up GLFW resources before exiting
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    // Create the renderer and initialize its resources
    Renderer renderer;
    renderer.init(); // Initialize the renderer

    // Main application loop
    // Continues running until the window receives a close request
    while (!glfwWindowShouldClose(window))
    {
        // Set the background color of the window
        glClearColor(0.10f, 0.12f, 0.18f, 1.0f);

        // Clear the color buffer using the previously specified color
        glClear(GL_COLOR_BUFFER_BIT);

        // Render the triangle using the custom renderer
        renderer.renderTriangle();

        // Display the rendered frame
        glfwSwapBuffers(window);

        // Process pending window and input events
        glfwPollEvents();
    }

    // Destroy the window and release its associated resources
    glfwDestroyWindow(window);

    // Shut down GLFW
    glfwTerminate();

    return 0;
}
