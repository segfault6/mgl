#version 440 core

layout (location = 0) in vec3 InPos;
layout (location = 1) in vec4 InColor;
layout (location = 2) in vec2 InTexCoords;

out vec4 color;
out vec2 texCoords;

uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;

void main() {
    gl_Position = proj * view * model * vec4(InPos, 1.0);

    color = InColor;
    texCoords = InTexCoords;
}
