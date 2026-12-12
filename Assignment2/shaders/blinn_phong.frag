#version 330 core

in vec3 v_world_position;
in vec3 v_world_normal;

uniform vec3 u_light_pos;
uniform vec3 u_camera_pos;
uniform vec3 u_base_color;
uniform float u_shininess;

out vec4 fragment_color;

void main() {
    // ===== STUDENT_TASK_BEGIN: assignment2_blinn_phong_fragment_shader =====

    vec3 n = normalize(v_world_normal);
    vec3 l = normalize(u_light_pos - v_world_position);
    vec3 v = normalize(u_camera_pos - v_world_position);
    vec3 h = normalize(l + v);
    vec3 ambient = 0.15 * u_base_color;
    vec3 diffuse = 0.75 * u_base_color * max(dot(n, l), 0.0);
    vec3 specular;
    if (dot(n, l) > 0.0)
        specular = 0.55 * pow(max(dot(n, h), 0.0), u_shininess) * vec3(1.0);
    else specular = vec3(0.0);
    
    fragment_color = vec4((ambient + diffuse + specular), 1.0);
    
    // ===== STUDENT_TASK_END: assignment2_blinn_phong_fragment_shader =====
}
