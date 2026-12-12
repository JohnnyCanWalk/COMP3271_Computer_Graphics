#version 330 core

in vec2 v_uv;
in vec3 v_world_normal;
in vec3 v_world_position;

uniform sampler2D u_texture;
uniform vec3 u_base_color;
uniform vec3 u_light_pos;
uniform vec3 u_camera_pos;
uniform float u_shininess;

out vec4 fragment_color;

void main() {
    // ===== STUDENT_TASK_BEGIN: assignment2_texture_fragment_shader =====

    vec4 texturesample = texture(u_texture, v_uv);

    vec3 n = normalize(v_world_normal);
    vec3 l = normalize(u_light_pos - v_world_position);
    vec3 v = normalize(u_camera_pos - v_world_position);
    vec3 h = normalize(l + v);
    vec3 diffusecolor = texturesample.rgb * u_base_color;
    vec3 ambient = 0.15 * diffusecolor;
    vec3 diffuse = 0.75 * diffusecolor * max(dot(n, l), 0.0);
    vec3 specular;
    if (dot(n, l) > 0.0)
        specular = 0.55 * pow(max(dot(n, h), 0.0), u_shininess) * vec3(1.0);
    else specular = vec3(0.0);
    
    fragment_color = vec4((ambient + diffuse + specular), 1.0);
    
    // ===== STUDENT_TASK_END: assignment2_texture_fragment_shader =====
}
