#include "emboss_filter.h"
#include "grayscale_filter.h"

static const int32_t MAX_COLOR_VALUE = 255;
static const int32_t MID_COLOR_VALUE = 128;

EmbossFilter::EmbossFilter(const int32_t& req_params, const std::vector<std::string>& params)
    : BaseFilter(req_params, params) {
    matrix_.push_back({-1, -1, 0});
    matrix_.push_back({-1, 0, 1});
    matrix_.push_back({0, 1, 1});
}

void EmbossFilter::Apply(Image& img) {
    GrayscaleFilter gs(0, {});
    gs.Apply(img);

    Image new_img = img;
    for (size_t x = 0; x < img.GetHeight(); ++x) {
        for (size_t y = 0; y < img.GetWidth(); ++y) {
            Pixel new_pixel = img.ApplyToPixel(x, y, matrix_);
            int32_t r = std::min(MAX_COLOR_VALUE, static_cast<int32_t>(new_pixel.red) + MID_COLOR_VALUE);
            int32_t g = std::min(MAX_COLOR_VALUE, static_cast<int32_t>(new_pixel.green) + MID_COLOR_VALUE);
            int32_t b = std::min(MAX_COLOR_VALUE, static_cast<int32_t>(new_pixel.blue) + MID_COLOR_VALUE);
            new_img.SetPixel(x, y, {static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b)});
        }
    }
    img = new_img;
}