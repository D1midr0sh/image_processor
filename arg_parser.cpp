#include "arg_parser.h"
#include "filters/base_filter.h"
#include "filters/blur_filter.h"
#include "filters/crop_filter.h"
#include "filters/negative_filter.h"
#include "filters/sharp_filter.h"
#include "filters/grayscale_filter.h"
#include "filters/edge_filter.h"
#include "filters/emboss_filter.h"
#include "filters/pixelify_filter.h"
#include "exceptions.h"
#include <iostream>
#include <algorithm>

ArgParser::ArgParser(int argc, char** argv) {
    arg_cnt_ = static_cast<size_t>(argc);
    args_.resize(arg_cnt_);
    for (size_t i = 0; i < arg_cnt_; ++i) {
        args_[i] = argv[i];
    }
}

const std::string& ArgParser::GetArg(size_t i) const {
    return args_.at(i);
}

std::string ArgParser::GetInputFile() const {
    return input_file_;
}

std::string ArgParser::GetOutputFile() const {
    return output_file_;
}

bool ArgParser::Parse() {
    if (arg_cnt_ < 3) {
        PrintHelp();
        return false;
    }
    input_file_ = GetArg(1);
    output_file_ = GetArg(2);
    for (size_t i = 3; i < arg_cnt_; ++i) {
        if (std::find(available_filters_.begin(), available_filters_.end(), args_[i]) == available_filters_.end()) {
            std::cerr << "Unknown filter: " << args_[i] << std::endl;
            PrintHelp();
            return false;
        }

        if (args_[i] == "-crop") {
            if (i + 2 >= arg_cnt_) {
                std::cerr << "Not enough arguments for crop filter" << std::endl;
                PrintHelp();
                return false;
            }
            std::vector<std::string> crop_args(2);
            crop_args[0] = GetArg(i + 1);
            crop_args[1] = GetArg(i + 2);
            i += 2;

            try {
                filters_to_apply.push_back(std::unique_ptr<BaseFilter>(new CropFilter(2, crop_args)));
            } catch (const WrongArgumentsException& wrong_arguments_exception) {
                std::cerr << "Error creating crop filter" << std::endl;
                PrintHelp();
                return false;
            }
        } else if (args_[i] == "-neg") {
            filters_to_apply.push_back(std::unique_ptr<BaseFilter>(new NegativeFilter(0, {})));
        } else if (args_[i] == "-sharp") {
            filters_to_apply.push_back(std::unique_ptr<BaseFilter>(new SharpFilter(0, {})));
        } else if (args_[i] == "-gs") {
            filters_to_apply.push_back(std::unique_ptr<BaseFilter>(new GrayscaleFilter(0, {})));
        } else if (args_[i] == "-edge") {
            if (i + 1 >= arg_cnt_) {
                std::cerr << "Not enough arguments for edge filter" << std::endl;
                PrintHelp();
                return false;
            }
            std::vector<std::string> edge_args(1);
            edge_args[0] = GetArg(++i);
            try {
                filters_to_apply.push_back(std::unique_ptr<BaseFilter>(new EdgeFilter(1, edge_args)));
            } catch (const WrongArgumentsException& wrong_arguments_exception) {
                std::cerr << "Error creating edge filter" << std::endl;
                PrintHelp();
                return false;
            }
        } else if (args_[i] == "-blur") {
            if (i + 1 >= arg_cnt_) {
                std::cerr << "Not enough arguments for blur filter" << std::endl;
                PrintHelp();
                return false;
            }
            std::vector<std::string> blur_args(1);
            blur_args[0] = GetArg(++i);
            try {
                filters_to_apply.push_back(std::unique_ptr<BaseFilter>(new BlurFilter(1, blur_args)));
            } catch (const WrongArgumentsException& wrong_arguments_exception) {
                std::cerr << "Error creating blur filter" << std::endl;
                PrintHelp();
                return false;
            }
        } else if (args_[i] == "-emboss") {
            filters_to_apply.push_back(std::unique_ptr<BaseFilter>(new EmbossFilter(0, {})));
        } else if (args_[i] == "-pixel") {
            if (i + 1 >= arg_cnt_) {
                std::cerr << "Not enough arguments for pixelify filter" << std::endl;
                PrintHelp();
                return false;
            }
            std::vector<std::string> pixelify_args(1);
            pixelify_args[0] = GetArg(++i);
            try {
                filters_to_apply.push_back(std::unique_ptr<BaseFilter>(new PixelifyFilter(1, pixelify_args)));
            } catch (const WrongArgumentsException& wrong_arguments_exception) {
                std::cerr << "Error creating pixelify filter" << std::endl;
                PrintHelp();
                return false;
            }
        }
    }
    return true;
}

void ArgParser::PrintHelp() {
    std::cout << std::endl;
    std::cout << "============================== Image Processor Guidelines =============================="
              << std::endl;
    std::cout << "Usage: ./image_processor <input_file> <output_file> [-<filter1_name> <filter1_args>] .." << std::endl;
    std::cout << std::endl;
    std::cout << "Available filters:" << std::endl << std::endl;
    std::cout << "-crop {width} {height}" << std::endl;
    std::cout << "    Crops the image to the specified width and height." << std::endl;
    std::cout << "    Width and height must be positive integers less than or equal to the original image dimensions."
              << std::endl;
    std::cout << "-neg" << std::endl;
    std::cout << "    Applies a negative filter to the image." << std::endl;
    std::cout << "-sharp" << std::endl;
    std::cout << "    Applies a sharpening filter to the image." << std::endl;
    std::cout << "-gs" << std::endl;
    std::cout << "    Applies a grayscale filter to the image." << std::endl;
    std::cout << "-edge {threshold}" << std::endl;
    std::cout << "    Applies an edge detection filter to the image with the specified threshold." << std::endl;
    std::cout << "    Threshold must be a real number between 0 and 1." << std::endl;
    std::cout << "-blur {sigma}" << std::endl;
    std::cout << "    Applies a Gaussian blur filter to the image with the specified sigma." << std::endl;
    std::cout << "    Sigma must be an integer." << std::endl;
    std::cout << "-emboss" << std::endl;
    std::cout << "    Applies an emboss filter to the image. Makes the image more metallic." << std::endl;
    std::cout << "-pixel {block_size}" << std::endl;
    std::cout << "    Applies a pixelation filter to the image with the specified block size." << std::endl;
    std::cout << "    Block size must be a positive integer." << std::endl;
}