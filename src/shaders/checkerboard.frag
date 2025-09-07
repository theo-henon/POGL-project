#version 330

in vec2 frag_uv;
out vec4 frag_color;

uniform vec3 u_color = vec3(1.0, 0.5, 0.0);
vec3 complementary_color = vec3(1.0) - u_color;

const float scale = 2.0;

void main()
{
    vec2 scaled_uv = frag_uv * scale;
    float checker = mod(floor(scaled_uv.x) + floor(scaled_uv.y), 2.0);
    vec3 final_color = mix(complementary_color, u_color, checker);

    frag_color = vec4(final_color, 1.0);
}
