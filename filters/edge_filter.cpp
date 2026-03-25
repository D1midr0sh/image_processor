#include "edge_filter.h"
#include "../exceptions.h"
#include "grayscale_filter.h"

static const int32_t EDGE_NUM = 4;
static const int32_t MAX_COLOR_VALUE = 255;

EdgeFilter::EdgeFilter(const int32_t& req_params, const std::vector<std::string>& params)
    : BaseFilter(req_params, params) {
    try {
        threshold_ = std::stod(params[0]);
    } catch (...) {
        throw WrongArgumentsException();
    }
    if (threshold_ < 0 || threshold_ > 1) {
        throw WrongArgumentsException();
    }
    matrix_.push_back({0, -1, 0});
    matrix_.push_back({-1, EDGE_NUM, -1});
    matrix_.push_back({0, -1, 0});
}

void EdgeFilter::Apply(Image& img) {
    GrayscaleFilter grayscale_filter(0, {});
    grayscale_filter.Apply(img);

    Image new_img = img;
    for (size_t x = 0; x < img.GetHeight(); ++x) {
        for (size_t y = 0; y < img.GetWidth(); ++y) {
            Pixel new_pixel = img.ApplyToPixel(x, y, matrix_);
            if (new_pixel.red / static_cast<double>(MAX_COLOR_VALUE) > threshold_) {
                new_img.SetPixel(x, y, {MAX_COLOR_VALUE, MAX_COLOR_VALUE, MAX_COLOR_VALUE});
            } else {
                new_img.SetPixel(x, y, {0, 0, 0});
            }
        }
    }
    img = new_img;
}
