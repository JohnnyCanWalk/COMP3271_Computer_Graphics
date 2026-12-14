#include "Renderer.hpp"

namespace a3 {
bool Sphere::Hit(const Ray &ray, double t_min, double t_max, HitRecord &hit) const {
    // ===== STUDENT_TASK_BEGIN: assignment3_sphere_hit =====
    // TODO: implement the handout task.

    Vec3 ominusc = ray.origin - center;
    double a = Dot(ray.direction, ray.direction);
    double b = Dot(ray.direction, ominusc);
    double c = Dot(ominusc, ominusc) - radius * radius;
    double delta = b * b - a * c;

    if (delta < 0 || a == 0) return false;

    double t_near = (-b - std::sqrt(delta)) / a;
    double t_far = (-b + std::sqrt(delta)) / a;
    
    if (t_near >= t_min && t_near <= t_max) {
        Vec3 outward = (ray.At(t_near) - center) / radius;
        SetHit(ray, t_near, outward, hit);
        return true;
    }
    else if (t_far >= t_min && t_far <= t_max) {
        Vec3 outward = (ray.At(t_far) - center) / radius;
        SetHit(ray, t_far, outward, hit);
        return true;
    }
    else return false; 

    // ===== STUDENT_TASK_END: assignment3_sphere_hit =====
}

bool Triangle::Hit(const Ray &ray, double t_min, double t_max, HitRecord &hit) const {
    // ===== STUDENT_TASK_BEGIN: assignment3_triangle_hit =====
    // TODO: implement the handout task.

    Vec3 e1 = b - a;
    Vec3 e2 = c - a;
    Vec3 plane = Cross(e1, e2);
    if (Dot(plane, plane) < nearzero) return false;

    Vec3 T = ray.origin - a;
    Vec3 P = Cross(ray.direction, e2);
    Vec3 Q = Cross(T, e1);

    double det = Dot(e1, P);
    if (std::abs(det) < nearzero) return false;

    double u = Dot(T, P) / det;
    if (u > 1 || u < 0) return false;

    double v = Dot(ray.direction, Q) / det;
    if (v > 1 || v < 0) return false;
    if (u + v > 1) return false;

    double t = Dot(e2, Q) / det;

    if (t >= t_min && t <= t_max) {
        Vec3 outward = Normalize(plane);
        SetHit(ray, t, outward, hit);
        return true;
    }

    return false;

    // ===== STUDENT_TASK_END: assignment3_triangle_hit =====
}
} // namespace a3
