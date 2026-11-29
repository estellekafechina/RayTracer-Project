#include "image/image.h"
#include "output/jpeg_saver.h"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#define STBI_ONLY_JPEG
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <cstdio>
#include <filesystem>
#include <memory>
#include <stdexcept>
#include <string>

using Catch::Matchers::WithinAbs;

TEST_CASE("JpegSaver writes a readable JPEG with the right colours", "[jpeg_saver]") {
    const std::string path = "jpeg_saver_test.jpg";
    Image image(32, 48);

    for (int row = 0; row < image.height(); ++row) {
        const Colour colour = row < 16 ? Colour(1.0, 0.0, 0.0) : Colour(0.0, 0.0, 1.0);
        for (int column = 0; column < image.width(); ++column) {
            image.setPixel(column, row, colour);
        }
    }

    const JpegSaver saver;
    saver.save(image, path);

    int width = 0;
    int height = 0;
    const std::unique_ptr<unsigned char, decltype(&stbi_image_free)> pixels(
        stbi_load(path.c_str(), &width, &height, nullptr, STBI_rgb),
        stbi_image_free
    );
    std::remove(path.c_str());

    REQUIRE(pixels != nullptr);
    REQUIRE(width == 32);
    REQUIRE(height == 48);

    const unsigned char* top = pixels.get() + (5 * width + 5) * 3;
    const unsigned char* bottom = pixels.get() + (40 * width + 25) * 3;
    const double tolerance = 5.0;
    REQUIRE_THAT(top[0], WithinAbs(255.0, tolerance));
    REQUIRE_THAT(top[1], WithinAbs(0.0, tolerance));
    REQUIRE_THAT(top[2], WithinAbs(0.0, tolerance));
    REQUIRE_THAT(bottom[0], WithinAbs(0.0, tolerance));
    REQUIRE_THAT(bottom[1], WithinAbs(0.0, tolerance));
    REQUIRE_THAT(bottom[2], WithinAbs(255.0, tolerance));
}

TEST_CASE("JpegSaver reports when the destination cannot be written", "[jpeg_saver]") {
    const Image image(1, 1);
    const JpegSaver saver;
    const std::string path = std::filesystem::current_path().string();

    REQUIRE_THROWS_AS(saver.save(image, path), std::runtime_error);
}

TEST_CASE("JpegSaver rejects dimensions outside the JPEG range", "[jpeg_saver]") {
    const JpegSaver saver;
    const std::string path = "jpeg_saver_invalid_size_test.jpg";

    REQUIRE_THROWS_AS(saver.save(Image(0, 1), path), std::runtime_error);
    REQUIRE_THROWS_AS(saver.save(Image(65536, 1), path), std::runtime_error);
}
