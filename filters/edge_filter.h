#pragma once

#include "base_filter.h"

class EdgeFilter : public BaseFilter {
public:
    EdgeFilter(const int32_t& req_params, const std::vector<std::string>& params);
    void Apply(Image& img) override;

private:
    double threshold_;
    std::vector<std::vector<int32_t>> matrix_;
};