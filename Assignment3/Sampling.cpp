#include "Renderer.hpp"

namespace a3 {
Vec3 SampleHemisphere(Vec3 normal, RNG &rng) {
    // ===== STUDENT_TASK_BEGIN: assignment3_sample_hemisphere =====
    // TODO: implement the handout task.

    double r1 = rng.Uniform();
    double r2 = rng.Uniform();
    double phi = 2 * pi * r2;
    double r = std::sqrt(r1);
    double x = r * std::cos(phi);
    double y = r * std::sin(phi);
    double z = std::sqrt(1 - r1);
    
    Vec3 tangent;
    if (std::abs(normal.x) > std::abs(normal.y)) {
        tangent = Normalize(Cross(normal, Vec3(0.0, 1.0, 0.0)));
    } else {
        tangent = Normalize(Cross(normal, Vec3(1.0, 0.0, 0.0)));
    }
    Vec3 bitangent = Cross(normal, tangent);

    return Normalize(tangent * x + bitangent * y + normal * z);
    
    // ===== STUDENT_TASK_END: assignment3_sample_hemisphere =====
}
} // namespace a3
