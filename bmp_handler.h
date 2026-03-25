#pragma once

#include "image.h"
#include <vector>
#include <string>

class BmpHandler {
public:
    explicit BmpHandler(const std::string& input_file_path, const std::string& output_file_path);
    Image Read() const;
    void Write(const Image& image) const;

private:
    std::string input_file_path_;
    std::string output_file_path_;
};