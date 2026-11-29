#include "geometry/triangle.h"

static Vector cross(const Vector& a, const Vector& b) {
    return Vector(
        a.y() * b.z() - a.z() * b.y(),
        a.z() * b.x() - a.x() * b.z(),
        a.x() * b.y() - a.y() * b.x()
    );
}

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, const Material& material)
    : _a(a), _b(b), _c(c), _material(material) {}

std::optional<Hit> Triangle::hit(const Ray& ray) const {
    const Vector ab = _b - _a;
    const Vector ac = _c - _a;
    const Vector normal = cross(ab, ac);
    const double normalDotDirection = normal.dot(ray.direction());

    if (normalDotDirection == 0.0) {
        return std::nullopt;
    }

    const double t = normal.dot(_a - ray.origin()) / normalDotDirection;
    if (t <= 0.0) {
        return std::nullopt;
    }

    const Vector point = ray.at(t);

    // A point inside the triangle is on the same side of all three directed edges.
    if (cross(ab, point - _a).dot(normal) < 0.0 ||
        cross(_c - _b, point - _b).dot(normal) < 0.0 ||
        cross(_a - _c, point - _c).dot(normal) < 0.0) {
        return std::nullopt;
    }

    return Hit{t, point, normal.normalised(), _material};
}
