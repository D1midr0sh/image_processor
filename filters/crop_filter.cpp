#include "crop_filter.h"
#include "../exceptions.h"

CropFilter::CropFilter(const int32_t& req_params, const std::vector<std::string>& params)
    : BaseFilter(req_params, params) {
    try {
        int32_t w = std::stoi(params[0]);
        int32_t h = std::stoi(params[1]);
        if (w <= 0 || h <= 0) {
            throw WrongArgumentsException();
        }
        new_width_ = static_cast<size_t>(w);
        new_height_ = static_cast<size_t>(h);
    } catch (...) {
        throw WrongArgumentsException();
    }
    if (new_height_ < 0 || new_width_ < 0) {
        throw WrongArgumentsException();
    }
}

void CropFilter::Apply(Image& image) {
    image.ResizeHeight(std::min(new_height_, image.GetHeight()));
    image.ResizeWidth(std::min(new_width_, image.GetWidth()));
}