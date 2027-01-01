// Specify GLSL version 3.30 and use the OpenGL Core Profile
#version 330 core

// Vertex position input from the vertex buffer
// Location 0 corresponds to the vertex attribute configured in OpenGL
layout (location = 0) in vec3 aPos;

void main()
{
    // Set the vertex position in clip space
    // Convert the 3-component position into a 4-component vector
    // The W component is set to 1.0
    gl_Position = vec4(aPos, 1.0);
}
