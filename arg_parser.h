#pragma once

#include "filters/base_filter.h"
#include <string>
#include <vector>
#include <memory>

class ArgParser {
public:
    ArgParser(int argc, char** argv);
    const std::string& GetArg(size_t i) const;
    std::string GetInputFile() const;
    std::string GetOutputFile() const;
    bool Parse();

    std::vector<std::unique_ptr<BaseFilter>> filters_to_apply;

private:
    size_t arg_cnt_;
    std::string input_file_;
    std::string output_file_;
    std::vector<std::string> args_;

    const std::vector<std::string> available_filters_ = {"-crop", "-gs",   "-neg",    "-sharp",
                                                         "-edge", "-blur", "-emboss", "-pixel"};

    void PrintHelp();
};