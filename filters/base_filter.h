#pragma once

#include "../image.h"
#include <string>
#include <vector>

class BaseFilter {
public:
    BaseFilter(const int32_t& req_params, const std::vector<std::string>& params);

    virtual ~BaseFilter();
    virtual void Apply(Image& image) = 0;

private:
    int32_t req_params_;
    std::vector<std::string> params_;
};
