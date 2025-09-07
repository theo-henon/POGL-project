#version 330

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec2 uv;

uniform mat4 u_model;
uniform mat4 u_view;
uniform mat4 u_proj;

out vec3 frag_normal;
out vec3 frag_world_pos;
out vec2 frag_uv;

void main() {
    gl_Position = u_proj * u_view * u_model * vec4(position, 1.0);
    frag_normal = mat3(transpose(inverse(u_model))) * normal;
    frag_world_pos = vec3(u_model * vec4(position, 1.0));
    frag_uv = uv;
}
