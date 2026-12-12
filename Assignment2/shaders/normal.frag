#version 330 core

in vec3 v_world_normal;
out vec4 fragment_color;

void main() {
    // ===== STUDENT_TASK_BEGIN: assignment2_normal_fragment_shader =====

    vec3 n_interp_normal = normalize(v_world_normal);
    vec3 n_rgb = n_interp_normal * 0.5 + 0.5;
    fragment_color = vec4(n_rgb, 1.0);

    // ===== STUDENT_TASK_END: assignment2_normal_fragment_shader =====
}
