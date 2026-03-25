#include "negative_filter.h"

static const int32_t MAX_COLOR_VALUE = 255;

NegativeFilter::NegativeFilter(const int32_t& req_params, const std::vector<std::string>& params)
    : BaseFilter(req_params, params) {
}

void NegativeFilter::Apply(Image& image) {
    for (int y = 0; y < image.GetHeight(); ++y) {
        for (int x = 0; x < image.GetWidth(); ++x) {
            Pixel pixel = image.GetPixel(y, x);
            pixel.red = MAX_COLOR_VALUE - pixel.red;
            pixel.green = MAX_COLOR_VALUE - pixel.green;
            pixel.blue = MAX_COLOR_VALUE - pixel.blue;
            image.SetPixel(y, x, pixel);
        }
    }
}
