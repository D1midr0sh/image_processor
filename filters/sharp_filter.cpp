#include "sharp_filter.h"

static const int32_t SHARP_NUM = 5;

SharpFilter::SharpFilter(const int32_t& req_params, const std::vector<std::string>& params)
    : BaseFilter(req_params, params) {
    matrix_.push_back({0, -1, 0});
    matrix_.push_back({-1, SHARP_NUM, -1});
    matrix_.push_back({0, -1, 0});
}

void SharpFilter::Apply(Image& img) {
    Image new_img = img;
    for (size_t x = 0; x < img.GetHeight(); ++x) {
        for (size_t y = 0; y < img.GetWidth(); ++y) {
            Pixel new_pixel = img.ApplyToPixel(x, y, matrix_);
            new_img.SetPixel(x, y, new_pixel);
        }
    }
    img = new_img;
}
