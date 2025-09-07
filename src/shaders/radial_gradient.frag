#version 330

in vec2 frag_uv;
out vec4 frag_color;

uniform vec3 u_color = vec3(1.0, 0.8, 0.0);
vec3 complementary_color = vec3(1.0) - u_color;

const float radius = 0.7;

void main()
{
    vec2 center = vec2(0.5, 0.5);
    float dist = distance(frag_uv, center);

    float t = smoothstep(0.0, radius, dist);

    vec3 color = mix(u_color, complementary_color, t);

    frag_color = vec4(color, 1.0);
}
