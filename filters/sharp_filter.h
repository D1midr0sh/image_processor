#pragma once

#include "base_filter.h"

class SharpFilter : public BaseFilter {
public:
    SharpFilter(const int32_t& req_params, const std::vector<std::string>& params);
    void Apply(Image& img) override;

private:
    std::vector<std::vector<int32_t>> matrix_;
};