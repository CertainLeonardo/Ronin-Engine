// Specify GLSL version 3.30 and use the OpenGL Core Profile
#version 330 core

// Output variable that stores the final fragment color
out vec4 FragColor;

void main()
{
    // Set the fragment color using RGBA values
    // Red: 1.0, Green: 0.3, Blue: 0.2, Alpha: 1.0
    FragColor = vec4(1.0, 0.3, 0.2, 1.0);
}
