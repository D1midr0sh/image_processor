#pragma once
#include "base_filter.h"

class PixelifyFilter : public BaseFilter {
public:
    PixelifyFilter(const int32_t& req_params, const std::vector<std::string>& params);
    void Apply(Image& img) override;

private:
    size_t block_size_;
};