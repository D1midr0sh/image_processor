#include "grayscale_filter.h"

static const double GRAY_RED = 0.299;
static const double GRAY_GREEN = 0.587;
static const double GRAY_BLUE = 0.114;

GrayscaleFilter::GrayscaleFilter(const int32_t& req_params, const std::vector<std::string>& params)
    : BaseFilter(req_params, params) {
}

void GrayscaleFilter::Apply(Image& img) {
    for (size_t x = 0; x < img.GetHeight(); ++x) {
        for (size_t y = 0; y < img.GetWidth(); ++y) {
            Pixel pixel = img.GetPixel(x, y);
            uint8_t gray =
                static_cast<uint8_t>(GRAY_RED * pixel.red + GRAY_GREEN * pixel.green + GRAY_BLUE * pixel.blue);
            img.SetPixel(x, y, {gray, gray, gray});
        }
    }
}
