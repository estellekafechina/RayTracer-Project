#pragma once

#include "geometry/shape.h"

class Triangle : public Shape {
public:
    Triangle(const Vector& a, const Vector& b, const Vector& c, const Material& material);

    std::optional<Hit> hit(const Ray& ray) const override;

private:
    Vector _a;
    Vector _b;
    Vector _c;
    Material _material;
};
