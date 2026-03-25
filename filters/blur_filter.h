#pragma once

#include "base_filter.h"

class BlurFilter : public BaseFilter {
public:
    BlurFilter(const int32_t& req_params, const std::vector<std::string>& params);
    void Apply(Image& img) override;

private:
    double sigma_;
};
