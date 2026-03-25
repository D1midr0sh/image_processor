#include "pixelify_filter.h"
#include "../exceptions.h"

PixelifyFilter::PixelifyFilter(const int32_t& req_params, const std::vector<std::string>& params)
    : BaseFilter(req_params, params) {
    try {
        int32_t block = std::stoi(params[0]);
        if (block <= 0) {
            throw WrongArgumentsException();
        }
        block_size_ = static_cast<size_t>(block);
    } catch (const WrongArgumentsException&) {
        throw;
    } catch (...) {
        throw WrongArgumentsException();
    }
}

void PixelifyFilter::Apply(Image& img) {
    Image new_img = img;
    size_t height = img.GetHeight();
    size_t width = img.GetWidth();

    for (size_t x = 0; x < height; x += block_size_) {
        for (size_t y = 0; y < width; y += block_size_) {
            uint32_t sum_r = 0;
            uint32_t sum_g = 0;
            uint32_t sum_b = 0;
            size_t count = 0;
            for (size_t bx = x; bx < std::min(x + block_size_, height); ++bx) {
                for (size_t by = y; by < std::min(y + block_size_, width); ++by) {
                    Pixel p = img.GetPixel(bx, by);
                    sum_r += p.red;
                    sum_g += p.green;
                    sum_b += p.blue;
                    ++count;
                }
            }
            Pixel avg = {static_cast<uint8_t>(sum_r / count), static_cast<uint8_t>(sum_g / count),
                         static_cast<uint8_t>(sum_b / count)};
            for (size_t bx = x; bx < std::min(x + block_size_, height); ++bx) {
                for (size_t by = y; by < std::min(y + block_size_, width); ++by) {
                    new_img.SetPixel(bx, by, avg);
                }
            }
        }
    }
    img = new_img;
}