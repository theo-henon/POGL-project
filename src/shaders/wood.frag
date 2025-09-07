#version 330

in vec2 frag_uv;
in vec3 frag_normal;
in vec3 frag_world_pos;

out vec4 frag_color;

uniform vec3 u_camera_pos;
uniform vec3 u_light_pos;
uniform vec3 u_light_color;
uniform vec3 u_ambient_color;

const vec3 color1 = vec3(0.6, 0.3, 0.1);
const vec3 color2 = vec3(0.4, 0.2, 0.05);
const float scale = 5.0;
const float ring_scale = 15.0;
const float turbulence_scale = 21.0;

// Simple pseudo-random function
float random(vec2 st) {
    return fract(sin(dot(st.xy, vec2(12, 78))) * 43758);
}

// Simplified Perlin noise function
float noise(vec2 st) {
    vec2 i = floor(st);
    vec2 f = fract(st);
    float a = random(i);
    float b = random(i + vec2(1.0, 0.0));
    float c = random(i + vec2(0.0, 1.0));
    float d = random(i + vec2(1.0, 1.0));
    vec2 u = f * f * (3.0 - 2.0 * f);
    return mix(a, b, u.x) + (c - a) * u.y * (1.0 - u.x) + (d - b) * u.x * u.y;
}

// Fractional Brownian motion for more natural turbulence
float fbm(vec2 st) {
    float v = 0.0;
    float a = 0.5;
    vec2 shift = vec2(100.0);
    for (int i = 0; i < 4; ++i) {
        v += a * noise(st);
        st = st * 2.0 + shift;
        a *= 0.5;
    }
    return v;
}

void main() {
    float wood_noise = fbm(frag_uv * scale);
    float turbulent_rings = sin((frag_uv.y + 0.2 * wood_noise) * ring_scale * 10.0) * 0.5 + 0.5;
    turbulent_rings = smoothstep(0.3, 0.7, turbulent_rings);
    float wood_pattern = mix(wood_noise, turbulent_rings, 0.6);
    vec3 diffuse_color = mix(color1, color2, wood_pattern * wood_pattern);

    // 2. Détermine les propriétés du matériau en fonction du motif
    float material_diffusion = mix(0.7, 0.9, wood_pattern); // Les parties claires diffusent plus
    float material_specular = mix(0.2, 0.5, wood_pattern); // Les parties claires sont plus spéculaires
    float material_shininess = mix(8.0, 64.0, wood_pattern); // Les parties claires sont plus brillantes

    // 3. Normalise les vecteurs
    vec3 normal = normalize(frag_normal);
    vec3 light_dir = normalize(u_light_pos - frag_world_pos);
    vec3 view_dir = normalize(u_camera_pos - frag_world_pos);
    vec3 reflect_dir = reflect(-light_dir, normal);

    // 4. Composante ambiante
    vec3 ambient = u_ambient_color * diffuse_color;

    // 5. Composante diffuse (Lambert)
    float diff = max(dot(normal, light_dir), 0.0);
    vec3 diffuse = diff * u_light_color * diffuse_color * material_diffusion;

    // 6. Composante spéculaire (Phong)
    float spec = pow(max(dot(view_dir, reflect_dir), 0.0), material_shininess);
    vec3 specular = material_specular * spec * u_light_color;

    // 7. Couleur finale
    vec3 final_color = ambient + diffuse + specular;
    frag_color = vec4(final_color, 1.0);
}
