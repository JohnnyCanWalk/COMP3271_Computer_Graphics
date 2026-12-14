#include "Renderer.hpp"

namespace a3 {
bool ScatterMirror(const Ray &ray, const HitRecord &hit, Vec3 &direction, Color &weight) {
    // ===== STUDENT_TASK_BEGIN: assignment3_mirror_bonus =====
    // TODO: implement the handout task.

    return false;
    // ===== STUDENT_TASK_END: assignment3_mirror_bonus =====
}

Color TracePath(const World &world, Ray ray, int max_depth, RNG &rng) {
    // ===== STUDENT_TASK_BEGIN: assignment3_trace_path =====
    // TODO: implement the handout task.

    Color radiance{0.0, 0.0, 0.0};
    Color throughput{1.0, 1.0, 1.0};

    for (int depth = 0; depth <= max_depth; ++depth) {
        HitRecord hit;
        if (!world.Hit(ray, ray_epsilon, infinity, hit)) break;

        Color emitted = hit.material->emission;

        bool is_emissive = hit.material->kind == MaterialKind::Emissive;
        if (is_emissive) {
            if (hit.front_face) {
                radiance = radiance + throughput * emitted;
            }
            break;
        }
        if (depth == max_depth) {
            break;
        }

        Vec3 newDir = SampleHemisphere(hit.normal, rng);
        throughput = throughput * hit.material->reflectance;

        ray = Ray{ hit.position + hit.normal * ray_epsilon, newDir };
    }

    return radiance;
    
    // ===== STUDENT_TASK_END: assignment3_trace_path =====
}
} // namespace a3
