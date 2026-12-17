#version 430
layout (location = 0) in vec3 i_vertex_position;

void main() {
    gl_Position = vec4(i_vertex_position, 1.0f);
}