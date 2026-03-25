#include "bmp_handler.h"
#include "exceptions.h"

#include <iostream>
#include <fstream>
#include <cstdint>
#include <vector>

static const size_t FILE_HEADER_SIZE = 14;
static const size_t DIB_HEADER_SIZE = 40;
static const size_t INT_BYTES = 4;
static const size_t BITS_PER_PIXEL = 24;
static const size_t BITS_IN_BYTE = 8;
static const size_t PIXEL_OFFSET = 10;
static const size_t COMPRESSION_BYTE = 30;
static const size_t BITS_PER_PIXEL_LOC = 28;

BmpHandler::BmpHandler(const std::string& input_file_path, const std::string& output_file_path)
    : input_file_path_(input_file_path), output_file_path_(output_file_path) {
}

uint32_t ReadFourBytes(const std::vector<uint8_t>& bytes, size_t pos) {
    uint32_t ans = 0;
    size_t to_shift = 0;
    for (size_t i = pos; i < pos + INT_BYTES; ++i) {
        ans += static_cast<uint32_t>(bytes[i]) << to_shift;
        to_shift += BITS_IN_BYTE;
    }
    return ans;
}

Image BmpHandler::Read() const {
    std::ifstream file(input_file_path_, std::ifstream::binary);
    if (!file.is_open()) {
        throw FileCouldNotOpenException();
    }

    file.seekg(0, file.end);
    auto length = static_cast<std::streamsize>(file.tellg());
    file.seekg(0, file.beg);
    if (length < 0) {
        throw FileIsNotBmpException();
    }

    if (static_cast<size_t>(length) < FILE_HEADER_SIZE + DIB_HEADER_SIZE) {
        throw FileIsNotBmpException();
    }

    std::vector<uint8_t> bytes(length);
    file.read(reinterpret_cast<char*>(bytes.data()), length);
    if (file.gcount() != length) {
        throw FileIsNotBmpException();
    }
    if ((static_cast<char>(bytes[0]) != 'B') || (static_cast<char>(bytes[1]) != 'M')) {
        throw FileIsNotBmpException();
    }

    uint32_t dib_size = ReadFourBytes(bytes, FILE_HEADER_SIZE);
    if (dib_size != DIB_HEADER_SIZE) {
        throw FileIsNotBmpException();
    }

    uint16_t bpp = bytes[BITS_PER_PIXEL_LOC] | (bytes[BITS_PER_PIXEL_LOC + 1] << BITS_IN_BYTE);
    if (bpp != BITS_PER_PIXEL) {
        throw FileIsNotBmpException();
    }

    uint32_t compression = ReadFourBytes(bytes, COMPRESSION_BYTE);
    if (compression != 0) {
        throw FileIsNotBmpException();
    }

    size_t width = ReadFourBytes(bytes, FILE_HEADER_SIZE + INT_BYTES);
    int32_t height_s = static_cast<int32_t>(ReadFourBytes(bytes, FILE_HEADER_SIZE + 2 * INT_BYTES));
    if (height_s <= 0) {
        throw FileIsNotBmpException();
    }
    size_t height = static_cast<size_t>(height_s);
    if (width == 0 || height == 0) {
        throw FileIsNotBmpException();
    }

    uint32_t pixel_offset = ReadFourBytes(bytes, PIXEL_OFFSET);
    if (pixel_offset != FILE_HEADER_SIZE + DIB_HEADER_SIZE) {
        throw FileIsNotBmpException();
    }

    std::vector<std::vector<Pixel>> pixels(height, std::vector<Pixel>(width));
    size_t x_size = (BITS_PER_PIXEL * width + (INT_BYTES * BITS_IN_BYTE) - 1) / (INT_BYTES * BITS_IN_BYTE) * INT_BYTES;
    size_t cur_pos = FILE_HEADER_SIZE + DIB_HEADER_SIZE;
    if (bytes.size() < FILE_HEADER_SIZE + DIB_HEADER_SIZE + height * x_size) {
        throw FileIsNotBmpException();
    }

    for (ssize_t x = static_cast<ssize_t>(height) - 1; x >= 0; --x) {
        for (size_t pos = cur_pos; pos < cur_pos + width * 3; pos += 3) {
            Pixel cur_pixel(bytes[pos + 2], bytes[pos + 1], bytes[pos]);
            size_t column = (pos - cur_pos) / 3;
            pixels.at(x).at(column) = cur_pixel;
        }
        cur_pos += x_size;
    }

    return Image(height, width, pixels);
}

void BmpHandler::Write(const Image& image) const {
    std::ofstream file(output_file_path_, std::ofstream::binary);
    if (!file.is_open()) {
        throw DirectoryDoesNotExistException();
    }

    file.write("BM", 2);
    uint32_t x_size =
        (BITS_PER_PIXEL * image.GetWidth() + (INT_BYTES * BITS_IN_BYTE) - 1) / (INT_BYTES * BITS_IN_BYTE) * INT_BYTES;
    auto file_size = FILE_HEADER_SIZE + DIB_HEADER_SIZE + image.GetHeight() * x_size;
    file.write(reinterpret_cast<const char*>(&file_size), INT_BYTES);
    file.write("\0\0\0\0", INT_BYTES);

    uint32_t pixel_array_offset = FILE_HEADER_SIZE + DIB_HEADER_SIZE;
    file.write(reinterpret_cast<const char*>(&pixel_array_offset), INT_BYTES);
    uint32_t dib_header = DIB_HEADER_SIZE;
    uint32_t image_width = image.GetWidth();
    uint32_t image_height = image.GetHeight();
    uint16_t color_planes = 1;
    uint16_t bits_per_pixel = BITS_PER_PIXEL;
    uint32_t compression = 0;

    file.write(reinterpret_cast<const char*>(&dib_header), INT_BYTES);
    file.write(reinterpret_cast<const char*>(&image_width), INT_BYTES);
    file.write(reinterpret_cast<const char*>(&image_height), INT_BYTES);
    file.write(reinterpret_cast<const char*>(&color_planes), INT_BYTES / 2);
    file.write(reinterpret_cast<const char*>(&bits_per_pixel), INT_BYTES / 2);
    file.write(reinterpret_cast<const char*>(&compression), INT_BYTES);

    const int zeros_cnt = 5;
    for (int i = 0; i < zeros_cnt; ++i) {
        file.write("\0\0\0\0", INT_BYTES);
    }

    for (ssize_t x = static_cast<ssize_t>(image.GetHeight()) - 1; x >= 0; --x) {
        std::vector<uint8_t> to_write(x_size, 0);
        for (size_t y = 0; y < image.GetWidth(); ++y) {
            Pixel cur_pixel = image.GetPixel(x, y);
            to_write[y * 3] = cur_pixel.blue;
            to_write[y * 3 + 1] = cur_pixel.green;
            to_write[y * 3 + 2] = cur_pixel.red;
        }
        file.write(reinterpret_cast<const char*>(to_write.data()), x_size);
    }
}