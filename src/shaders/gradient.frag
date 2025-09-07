#version 330

in vec2 frag_uv;
out vec4 frag_color;

void main()
{
    frag_color = vec4(frag_uv.x, frag_uv.y, 0.0, 1.0);
}
