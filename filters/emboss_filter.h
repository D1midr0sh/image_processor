#pragma once
#include "base_filter.h"

class EmbossFilter : public BaseFilter {
public:
    EmbossFilter(const int32_t& req_params, const std::vector<std::string>& params);
    void Apply(Image& img) override;

private:
    std::vector<std::vector<int32_t>> matrix_;
};