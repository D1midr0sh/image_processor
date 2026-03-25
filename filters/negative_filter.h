#pragma once

#include "base_filter.h"

class NegativeFilter : public BaseFilter {
public:
    NegativeFilter(const int32_t& req_params, const std::vector<std::string>& params);
    void Apply(Image& img) override;
};