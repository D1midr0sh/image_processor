#include "image.h"
#include <cstdint>

static const int32_t MAX_COLOR_VALUE = 255;

Image::Image(const size_t& height, const size_t& width, const std::vector<std::vector<Pixel>>& pixels) {
    height_ = height;
    width_ = width;
    pixels_.resize(height_);
    for (size_t i = 0; i < height_; ++i) {
        pixels_[i].resize(width_);
        for (size_t j = 0; j < width_; ++j) {
            SetPixel(i, j, pixels[i][j]);
        }
    }
}

void Image::SetPixel(const size_t& x, const size_t& y, const Pixel& pixel) {
    pixels_.at(x).at(y) = pixel;
}

Pixel Image::GetPixel(const size_t& x, const size_t& y) const {
    return pixels_.at(x).at(y);
}

size_t Image::GetWidth() const {
    return width_;
}

size_t Image::GetHeight() const {
    return height_;
}

void Image::ResizeWidth(const size_t& new_width) {
    for (size_t i = 0; i < height_; ++i) {
        pixels_[i].resize(new_width);
    }
    width_ = new_width;
}

void Image::ResizeHeight(const size_t& new_height) {
    pixels_.resize(new_height, std::vector<Pixel>(width_));
    height_ = new_height;
}

void Closest(int32_t& x, int32_t& y, const size_t& width, const size_t& height) {
    if (x < 0) {
        ++x;
    } else if (x >= static_cast<int32_t>(height)) {
        --x;
    }
    if (y < 0) {
        ++y;
    } else if (y >= static_cast<int32_t>(width)) {
        --y;
    }
}

Pixel Image::ApplyToPixel(const size_t& x, const size_t& y, const std::vector<std::vector<int32_t>>& filter) const {
    int32_t new_red = 0;
    int32_t new_green = 0;
    int32_t new_blue = 0;

    for (int32_t i = -1; i <= 1; ++i) {
        for (int32_t j = -1; j <= 1; ++j) {
            int32_t x_closest = static_cast<int32_t>(x) + i;
            int32_t y_closest = static_cast<int32_t>(y) + j;

            Closest(x_closest, y_closest, width_, height_);

            Pixel pixel = GetPixel(x_closest, y_closest);
            new_red += pixel.red * filter[i + 1][j + 1];
            new_green += pixel.green * filter[i + 1][j + 1];
            new_blue += pixel.blue * filter[i + 1][j + 1];
        }
    }
    new_red = std::max(0, std::min(MAX_COLOR_VALUE, new_red));
    new_green = std::max(0, std::min(MAX_COLOR_VALUE, new_green));
    new_blue = std::max(0, std::min(MAX_COLOR_VALUE, new_blue));

    return {static_cast<uint8_t>(new_red), static_cast<uint8_t>(new_green), static_cast<uint8_t>(new_blue)};
}
