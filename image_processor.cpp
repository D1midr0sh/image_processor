#include "bmp_handler.h"
#include "arg_parser.h"
#include "exceptions.h"

#include <iostream>
#include <memory>

int main(int argc, char** argv) {

    ArgParser parser(argc, argv);
    if (!parser.Parse()) {
        return 0;
    }

    try {
        BmpHandler bmp_handler(parser.GetInputFile(), parser.GetOutputFile());
        Image image = bmp_handler.Read();
        for (const auto& filter : parser.filters_to_apply) {
            filter->Apply(image);
        }
        bmp_handler.Write(image);
    } catch (const FileIsNotBmpException& bmp_exception) {
        std::cout << "The file you are trying to open is not a bitmap image." << std::endl;
    } catch (const FileCouldNotOpenException& file_open_exception) {
        std::cout << "The file you are trying to open doesn't exist or cannot be read." << std::endl;
    } catch (const DirectoryDoesNotExistException& directory_does_not_exist_exception) {
        std::cout << "The directory you're trying to load the file to does not exist." << std::endl;
    } catch (const std::exception& e) {
        std::cout << "An error occurred while processing the image: " << e.what() << std::endl;
    }

    return 0;
}
