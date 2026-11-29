#include "output/jpeg_saver.h"

#include "image/image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

#include <cmath>
#include <stdexcept>
#include <vector>

static unsigned char toByte(double value) {
    return static_cast<unsigned char>(std::lround(value * 255.0));
}

void JpegSaver::save(const Image& image, const std::string& path) const {
    const int width = image.width();
    const int height = image.height();
    const int maxDimension = 65535;
    if (width <= 0 || height <= 0 || width > maxDimension || height > maxDimension) {
        throw std::runtime_error("JPEG dimensions must be between 1 and 65535");
    }

    const int channels = 3;
    const int quality = 95;
    std::vector<unsigned char> pixels;
    pixels.reserve(static_cast<std::size_t>(width) * height * channels);

    for (int row = 0; row < height; ++row) {
        for (int column = 0; column < width; ++column) {
            const Colour colour = image.pixel(column, row);
            pixels.push_back(toByte(colour.r()));
            pixels.push_back(toByte(colour.g()));
            pixels.push_back(toByte(colour.b()));
        }
    }

    if (stbi_write_jpg(path.c_str(), width, height, channels, pixels.data(), quality) == 0) {
        throw std::runtime_error("Could not save JPEG to " + path);
    }
}
