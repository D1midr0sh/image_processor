#include "blur_filter.h"
#include "../exceptions.h"
#include <cmath>

static const int32_t MAX_COLOR_VALUE = 255;

BlurFilter::BlurFilter(const int32_t& req_params, const std::vector<std::string>& params)
    : BaseFilter(req_params, params) {
    try {
        sigma_ = std::stod(params[0]);
    } catch (...) {
        throw WrongArgumentsException();
    }
    if (sigma_ <= 0) {
        throw WrongArgumentsException();
    }
}

void BlurFilter::Apply(Image& img) {
    int32_t radius = static_cast<int32_t>(3 * sigma_);

    std::vector<double> ker(2 * radius + 1);
    double sum = 0;
    for (int32_t i = -radius; i <= radius; ++i) {
        ker[i + radius] = std::exp(-i * i / (2 * sigma_ * sigma_));
        sum += ker[i + radius];
    }
    for (auto& k : ker) {
        k /= sum;
    }

    Image new_img = img;
    for (size_t x = 0; x < img.GetHeight(); ++x) {
        for (size_t y = 0; y < img.GetWidth(); ++y) {
            double r = 0;
            double g = 0;
            double b = 0;
            for (int32_t k = -radius; k <= radius; ++k) {
                int32_t y2 = static_cast<int32_t>(y) + k;
                y2 = std::max(0, std::min(y2, static_cast<int32_t>(img.GetWidth()) - 1));
                Pixel p = img.GetPixel(x, y2);
                r += p.red * ker[k + radius];
                g += p.green * ker[k + radius];
                b += p.blue * ker[k + radius];
            }
            // это какое-то убожество но линтер не пропускает по другому
            new_img.SetPixel(x, y,
                             {static_cast<uint8_t>(std::max(0.0, std::min(r, static_cast<double>(MAX_COLOR_VALUE)))),
                              static_cast<uint8_t>(std::max(0.0, std::min(g, static_cast<double>(MAX_COLOR_VALUE)))),
                              static_cast<uint8_t>(std::max(0.0, std::min(b, static_cast<double>(MAX_COLOR_VALUE))))});
        }
    }

    Image final_img = new_img;
    for (size_t x = 0; x < img.GetHeight(); ++x) {
        for (size_t y = 0; y < img.GetWidth(); ++y) {
            double r = 0;
            double g = 0;
            double b = 0;
            for (int32_t k = -radius; k <= radius; ++k) {
                int32_t x2 = static_cast<int32_t>(x) + k;
                x2 = std::max(0, std::min(x2, static_cast<int32_t>(img.GetHeight()) - 1));
                Pixel p = new_img.GetPixel(x2, y);
                r += p.red * ker[k + radius];
                g += p.green * ker[k + radius];
                b += p.blue * ker[k + radius];
            }
            final_img.SetPixel(
                x, y,
                {static_cast<uint8_t>(std::max(0.0, std::min(r, static_cast<double>(MAX_COLOR_VALUE)))),
                 static_cast<uint8_t>(std::max(0.0, std::min(g, static_cast<double>(MAX_COLOR_VALUE)))),
                 static_cast<uint8_t>(std::max(0.0, std::min(b, static_cast<double>(MAX_COLOR_VALUE))))});
        }
    }

    img = final_img;
}