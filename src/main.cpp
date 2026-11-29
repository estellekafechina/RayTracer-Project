#include "geometry/plane.h"
#include "geometry/sphere.h"
#include "geometry/triangle.h"
#include "image/image.h"
#include "output/jpeg_saver.h"
#include "render/camera.h"
#include "scene/scene.h"

#include <iostream>
#include <memory>
#include <string>

int main() {
    const Camera camera(
        Vector(0.0, 0.0, -1.0),
        Vector(0.0, 0.0, 0.0),
        2.0
    );
    Scene scene(Vector(-1.0, 1.0, -1.0));
    scene.add(std::make_unique<Sphere>(
        Vector(0.0, 0.0, 9.0),
        5.0,
        Material(Colour(1.0, 0.0, 0.0))
    ));
    scene.add(std::make_unique<Plane>(
        Vector(0.0, -5.0, 0.0),
        Vector(0.0, 1.0, 0.0),
        Material(Colour(0.8, 0.8, 0.8))
    ));
    scene.add(std::make_unique<Triangle>(
        Vector(-5.5, -1.5, 5.0),
        Vector(-4.5, 2.4, 5.0),
        Vector(-3.65, -1.5, 5.0),
        Material(Colour(0.1, 0.7, 1.0))
    ));
    const Image image = camera.render(scene, 400, 300);

    const std::string path = "image.jpg";
    const JpegSaver saver;
    saver.save(image, path);

    std::cout << path << '\n';

    return 0;
}
