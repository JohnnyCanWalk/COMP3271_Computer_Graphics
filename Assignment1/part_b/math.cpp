#include "math.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

Vec3 operator+(const Vec3 &lhs, const Vec3 &rhs) {
    return {lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z};
}

Vec3 operator-(const Vec3 &lhs, const Vec3 &rhs) {
    return {lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z};
}

Vec3 operator*(const Vec3 &vector, float scalar) {
    return {vector.x * scalar, vector.y * scalar, vector.z * scalar};
}

Vec3 operator/(const Vec3 &vector, float scalar) {
    if (std::abs(scalar) < 1.0e-8F) { throw std::runtime_error("Division by zero"); }
    return {vector.x / scalar, vector.y / scalar, vector.z / scalar};
}

float Dot(const Vec3 &lhs, const Vec3 &rhs) {
    return lhs.x * rhs.x + lhs.y * rhs.y + lhs.z * rhs.z;
}

Vec3 Cross(const Vec3 &lhs, const Vec3 &rhs) {
    return {
        lhs.y * rhs.z - lhs.z * rhs.y,
        lhs.z * rhs.x - lhs.x * rhs.z,
        lhs.x * rhs.y - lhs.y * rhs.x,
    };
}

float Length(const Vec3 &vector) { return std::sqrt(Dot(vector, vector)); }

Vec3 Normalize(const Vec3 &vector) {
    const float length = Length(vector);
    if (length < 1.0e-8F) { return {}; }
    return vector / length;
}

float Radians(float degrees) {
    constexpr float pi = 3.14159265358979323846F;
    return degrees * pi / 180.0F;
}

Mat4 Mat4::Identity() {
    Mat4 result;
    result.at(0, 0) = 1.0F;
    result.at(1, 1) = 1.0F;
    result.at(2, 2) = 1.0F;
    result.at(3, 3) = 1.0F;
    return result;
}

float &Mat4::at(int row, int column) { return values[static_cast<std::size_t>(column * 4 + row)]; }

const float &Mat4::at(int row, int column) const {
    return values[static_cast<std::size_t>(column * 4 + row)];
}

const float *Mat4::data() const { return values.data(); }

Mat4 operator*(const Mat4 &lhs, const Mat4 &rhs) {
    Mat4 result;
    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
            for (int k = 0; k < 4; ++k) {
                result.at(row, column) += lhs.at(row, k) * rhs.at(k, column);
            }
        }
    }
    return result;
}

Vec3 TransformPoint(const Mat4 &matrix, const Vec3 &point) {
    const float x = matrix.at(0, 0) * point.x + matrix.at(0, 1) * point.y
                    + matrix.at(0, 2) * point.z + matrix.at(0, 3);
    const float y = matrix.at(1, 0) * point.x + matrix.at(1, 1) * point.y
                    + matrix.at(1, 2) * point.z + matrix.at(1, 3);
    const float z = matrix.at(2, 0) * point.x + matrix.at(2, 1) * point.y
                    + matrix.at(2, 2) * point.z + matrix.at(2, 3);
    const float w = matrix.at(3, 0) * point.x + matrix.at(3, 1) * point.y
                    + matrix.at(3, 2) * point.z + matrix.at(3, 3);
    if (std::abs(w) < 1.0e-8F || std::abs(w - 1.0F) < 1.0e-8F) { return {x, y, z}; }
    return {x / w, y / w, z / w};
}

Mat4 MakeTranslationMatrix(const Vec3 &translation) {
    // ===== STUDENT_TASK_BEGIN: part_b_translation_matrix =====
    Mat4 T = Mat4::Identity();
    T.at(0, 3) = translation.x;
    T.at(1, 3) = translation.y;
    T.at(2, 3) = translation.z;
    return T;
    // translation vector is pasted onto the last column of the identity matrix
    // ===== STUDENT_TASK_END: part_b_translation_matrix =====
}

Mat4 MakeRotationXMatrix(float radians) {
    // ===== STUDENT_TASK_BEGIN: part_b_rotation_x_matrix =====
    Mat4 Rx = Mat4::Identity();
    Rx.at(1, 1) = std::cos(radians);
    Rx.at(1, 2) = -std::sin(radians);
    Rx.at(2, 1) = std::sin(radians);
    Rx.at(2, 2) = std::cos(radians);
    return Rx;
    // other than row 4 and column 4, row 1 and column 1 are also untouched
    // ===== STUDENT_TASK_END: part_b_rotation_x_matrix =====
}

Mat4 MakeRotationYMatrix(float radians) {
    // ===== STUDENT_TASK_BEGIN: part_b_rotation_y_matrix =====
    Mat4 Ry = Mat4::Identity();
    Ry.at(0, 0) = std::cos(radians);
    Ry.at(0, 2) = std::sin(radians);
    Ry.at(2, 0) = -std::sin(radians);
    Ry.at(2, 2) = std::cos(radians);
    return Ry;
    // other than row 4 and column 4, row 2 and column 2 are also untouched
    // ===== STUDENT_TASK_END: part_b_rotation_y_matrix =====
}

Mat4 MakeRotationZMatrix(float radians) {
    // ===== STUDENT_TASK_BEGIN: part_b_rotation_z_matrix =====
    Mat4 Rz = Mat4::Identity();
    Rz.at(0, 0) = std::cos(radians);
    Rz.at(0, 1) = -std::sin(radians);
    Rz.at(1, 0) = std::sin(radians);
    Rz.at(1, 1) = std::cos(radians);
    return Rz;
    // other than row 4 and column 4, row 3 and column 3 are also untouched
    // ===== STUDENT_TASK_END: part_b_rotation_z_matrix =====
}

Mat4 MakeScaleMatrix(const Vec3 &scale) {
    // ===== STUDENT_TASK_BEGIN: part_b_scale_matrix =====
    Mat4 S = Mat4::Identity();
    S.at(0, 0) = scale.x;
    S.at(1, 1) = scale.y;
    S.at(2, 2) = scale.z;
    return S;
    // the scale matrix is a diagonal matrix where entry (0,0) scales the x axis, entry (1,1) scales the y axis, and entry (2,2) scales the z axis. The last row and column are untouched.
    // ===== STUDENT_TASK_END: part_b_scale_matrix =====
}

Quat EulerToQuat(const Vec3 &rotation_degrees) {
    // ===== STUDENT_TASK_BEGIN: part_b_euler_to_quat =====
    Quat qx = MakeAxisAngleQuat({1, 0, 0}, rotation_degrees.x);
    Quat qy = MakeAxisAngleQuat({0, 1, 0}, rotation_degrees.y);
    Quat qz = MakeAxisAngleQuat({0, 0, 1}, rotation_degrees.z);
    Quat q = QuatMultiply(qz, QuatMultiply(qy, qx));
    return q;
    //treat each euler angle as a rotation about its corresponding axis, so we can convert it into axis angle representation, and then turn that into a quaternion. rotation order is not commutative, so to preserve the order as it was in euler angle representation, the quaternion multiplication order is qz * qy * qx that mimics Rz * Ry * Rx.
}

Quat MakeAxisAngleQuat(const Vec3 &axis, float degrees) {
    const Vec3 normalized_axis = Normalize(axis);
    if (Length(normalized_axis) < 1.0e-8F) { return {}; }

    const float half_angle = Radians(degrees) * 0.5F;
    const float sine = std::sin(half_angle);
    return QuatNormalize({
        std::cos(half_angle),
        normalized_axis.x * sine,
        normalized_axis.y * sine,
        normalized_axis.z * sine,
    });
}

Quat QuatMultiply(const Quat &lhs, const Quat &rhs) {
    // ===== STUDENT_TASK_BEGIN: part_b_quat_multiply =====
    Vec3 vlhs{lhs.x, lhs.y, lhs.z};
    Vec3 vrhs{rhs.x, rhs.y, rhs.z};
    Quat q = {};
    Vec3 qvTemp = {};
    q.w = lhs.w * rhs.w - Dot(vlhs, vrhs);
    qvTemp = vrhs * lhs.w + vlhs * rhs.w + Cross(vlhs, vrhs);
    q.x = qvTemp.x;
    q.y = qvTemp.y;
    q.z = qvTemp.z;
    return q;
    // ===== STUDENT_TASK_END: part_b_quat_multiply =====
}

Quat QuatNormalize(const Quat &quat) {
    // ===== STUDENT_TASK_BEGIN: part_b_quat_normalize =====
    Quat uq = {};
    float length = std::sqrt(quat.w * quat.w + quat.x * quat.x + quat.y * quat.y + quat.z * quat.z);
    if (length < 1.0e-8F) 
        return uq = {};
    uq.w = quat.w / length;
    uq.x = quat.x / length;
    uq.y = quat.y / length;
    uq.z = quat.z / length;
    return uq;
    // ===== STUDENT_TASK_END: part_b_quat_normalize =====
}

Mat4 MakeRotationMatrix(const Quat &quat) {
    // ===== STUDENT_TASK_BEGIN: part_b_quat_to_matrix =====
    Mat4 R = Mat4::Identity();
    R.at(0, 0) = 1 - 2 * (quat.y * quat.y + quat.z * quat.z);
    R.at(0, 1) = 2 * (quat.x * quat.y -quat.w * quat.z);
    R.at(0, 2) = 2 * (quat.x * quat.z + quat.w * quat.y);
    R.at(1, 0) = 2 * (quat.x * quat.y + quat.w * quat.z);
    R.at(1, 1) = 1 - 2 * (quat.x * quat.x + quat.z * quat.z);
    R.at(1, 2) = 2 * (quat.y * quat.z - quat.w * quat.x);
    R.at(2, 0) = 2 * (quat.x * quat.z - quat.w * quat.y);
    R.at(2, 1) = 2 * (quat.y * quat.z + quat.w * quat.x);
    R.at(2, 2) = 1 - 2 * (quat.x * quat.x + quat.y * quat.y);
    return R;
    // no matrix multiplication needed, entries are calculated directly from quaternion components.
    // ===== STUDENT_TASK_END: part_b_quat_to_matrix =====
}

Mat4 ComposeModelMatrixEuler(const Transform &transform) {
    // ===== STUDENT_TASK_BEGIN: part_b_compose_model_matrix_euler =====
    Mat4 T = MakeTranslationMatrix(transform.translation);
    Mat4 Rx = MakeRotationXMatrix(Radians(transform.rotation_degrees.x));
    Mat4 Ry = MakeRotationYMatrix(Radians(transform.rotation_degrees.y));
    Mat4 Rz = MakeRotationZMatrix(Radians(transform.rotation_degrees.z));
    Mat4 S = MakeScaleMatrix(transform.scale);
    return T * Rz * Ry * Rx * S;
    // rotation is done after scaling so as to not move the axes that the scaling operation depends on. translation is last because it moves the object away from the origin which both rotation and scaling depend on as an anchor point.
    // ===== STUDENT_TASK_END: part_b_compose_model_matrix_euler =====
}

Mat4 ComposeModelMatrixQuat(const Vec3 &translation, const Quat &rotation, const Vec3 &scale) {
    // ===== STUDENT_TASK_BEGIN: part_b_compose_model_matrix_quat =====
    Mat4 T = MakeTranslationMatrix(translation);
    Mat4 Q = MakeRotationMatrix(rotation);
    Mat4 S = MakeScaleMatrix(scale);
    return T * Q * S;
    // same as the euler version.
    // ===== STUDENT_TASK_BEGIN: part_b_compose_model_matrix_quat =====
}

Mat4 MakePerspective(float vertical_fov_radians, float aspect, float near_plane, float far_plane) {
    Mat4 result;
    const float focal = 1.0F / std::tan(vertical_fov_radians * 0.5F);
    result.at(0, 0) = focal / std::max(aspect, 1.0e-6F);
    result.at(1, 1) = focal;
    result.at(2, 2) = (far_plane + near_plane) / (near_plane - far_plane);
    result.at(2, 3) = (2.0F * far_plane * near_plane) / (near_plane - far_plane);
    result.at(3, 2) = -1.0F;
    return result;
}

Mat4 MakeLookAt(const Vec3 &eye, const Vec3 &target, const Vec3 &up) {
    const Vec3 forward = Normalize(target - eye);
    const Vec3 right = Normalize(Cross(forward, up));
    const Vec3 camera_up = Cross(right, forward);

    Mat4 result = Mat4::Identity();
    result.at(0, 0) = right.x;
    result.at(0, 1) = right.y;
    result.at(0, 2) = right.z;
    result.at(0, 3) = -Dot(right, eye);
    result.at(1, 0) = camera_up.x;
    result.at(1, 1) = camera_up.y;
    result.at(1, 2) = camera_up.z;
    result.at(1, 3) = -Dot(camera_up, eye);
    result.at(2, 0) = -forward.x;
    result.at(2, 1) = -forward.y;
    result.at(2, 2) = -forward.z;
    result.at(2, 3) = Dot(forward, eye);
    return result;
}
