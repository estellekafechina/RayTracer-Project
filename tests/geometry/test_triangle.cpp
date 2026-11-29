#include "geometry/triangle.h"
#include "test_helpers.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

using Catch::Matchers::WithinAbs;

TEST_CASE("A triangle accepts only forward hits within its edges", "[triangle]") {
    const Colour colour(0.0, 1.0, 0.0);
    const Triangle triangle(
        Vector(0.0, 0.0, 5.0),
        Vector(4.0, 0.0, 5.0),
        Vector(0.0, 4.0, 8.0),
        Material(colour)
    );

    SECTION("A ray hits the interior of the triangle") {
        const Ray ray(Vector(1.0, 1.0, -0.25), Vector(0.0, 0.0, 2.0));

        const std::optional<Hit> hit = triangle.hit(ray);

        // The point is A + (B - A) / 4 + (C - A) / 4.
        REQUIRE(hit.has_value());
        REQUIRE_THAT(hit->t, WithinAbs(3.0, tolerance));
        requireVectorsEqual(hit->point, Vector(1.0, 1.0, 5.75));
        requireVectorsEqual(hit->normal, Vector(0.0, -0.6, 0.8));
        requireColoursEqual(hit->material.colour(), colour);
    }

    SECTION("A ray hits an edge of the triangle") {
        const Ray ray(Vector(2.0, 2.0, 0.0), Vector(0.0, 0.0, 1.0));

        const std::optional<Hit> hit = triangle.hit(ray);

        REQUIRE(hit.has_value());
        REQUIRE_THAT(hit->t, WithinAbs(6.5, tolerance));
        requireVectorsEqual(hit->point, Vector(2.0, 2.0, 6.5));
    }

    SECTION("A ray crosses the plane outside the triangle") {
        const Ray ray(Vector(3.0, 3.0, 0.0), Vector(0.0, 0.0, 1.0));

        REQUIRE_FALSE(triangle.hit(ray).has_value());
    }

    SECTION("The triangle is behind the ray origin") {
        const Ray ray(Vector(1.0, 1.0, 7.75), Vector(0.0, 0.0, 2.0));

        REQUIRE_FALSE(triangle.hit(ray).has_value());
    }

    SECTION("A ray is parallel to the triangle") {
        const Ray ray(Vector(1.0, 1.0, 0.0), Vector(1.0, 0.0, 0.0));

        REQUIRE_FALSE(triangle.hit(ray).has_value());
    }
}

TEST_CASE("A triangle with collinear vertices has no hit", "[triangle]") {
    const Triangle triangle(
        Vector(0.0, 0.0, 5.0),
        Vector(1.0, 1.0, 5.0),
        Vector(2.0, 2.0, 5.0),
        Material(Colour(0.0, 1.0, 0.0))
    );
    const Ray ray(Vector(1.0, 1.0, 0.0), Vector(0.0, 0.0, 1.0));

    REQUIRE_FALSE(triangle.hit(ray).has_value());
}
