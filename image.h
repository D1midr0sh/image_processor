#pragma once

#include "pixel.h"
#include <vector>

class Image {
public:
    Image(const size_t& height, const size_t& width, const std::vector<std::vector<Pixel>>& pixels);
    void SetPixel(const size_t& x, const size_t& y, const Pixel& pixel);
    Pixel GetPixel(const size_t& x, const size_t& y) const;
    size_t GetWidth() const;
    size_t GetHeight() const;
    void ResizeWidth(const size_t& new_width);
    void ResizeHeight(const size_t& new_height);

    Pixel ApplyToPixel(const size_t& x, const size_t& y, const std::vector<std::vector<int32_t>>& filter) const;

private:
    size_t width_;
    size_t height_;
    std::vector<std::vector<Pixel>> pixels_;
};