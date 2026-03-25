#include "base_filter.h"
#include "../exceptions.h"

BaseFilter::~BaseFilter() {
}

BaseFilter::BaseFilter(const int32_t& req_params, const std::vector<std::string>& params) {
    if (params.size() != req_params) {
        throw WrongArgumentsException();
    }
    req_params_ = req_params;
    params_ = params;
}