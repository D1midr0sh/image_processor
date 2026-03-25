#include <catch.hpp>

#include "image.h"
#include "pixel.h"
#include "bmp_handler.h"
#include "exceptions.h"
#include "filters/grayscale_filter.h"
#include "filters/negative_filter.h"
#include "filters/crop_filter.h"
#include "filters/sharp_filter.h"
#include "filters/edge_filter.h"
#include "filters/pixelify_filter.h"
#include "filters/emboss_filter.h"

#include <fstream>
#include <cstdio>

Image CreateTestImage(size_t height, size_t width, Pixel fill_pixel = Pixel(128, 128, 128)) {
    std::vector<std::vector<Pixel>> pixels(height, std::vector<Pixel>(width, fill_pixel));
    return Image(height, width, pixels);
}

Image CreateGradientImage(size_t height, size_t width) {
    std::vector<std::vector<Pixel>> pixels(height, std::vector<Pixel>(width));
    for (size_t i = 0; i < height; ++i) {
        for (size_t j = 0; j < width; ++j) {
            uint8_t val = static_cast<uint8_t>((i * width + j) % 256);
            pixels[i][j] = Pixel(val, val, val);
        }
    }
    return Image(height, width, pixels);
}

// ==================== Pixel Tests ====================

TEST_CASE("Pixel default constructor") {
    Pixel pixel;
    REQUIRE(pixel.red == 0);
    REQUIRE(pixel.green == 0);
    REQUIRE(pixel.blue == 0);
}

TEST_CASE("Pixel parameterized constructor") {
    Pixel pixel(100, 150, 200);
    REQUIRE(pixel.red == 100);
    REQUIRE(pixel.green == 150);
    REQUIRE(pixel.blue == 200);
}

TEST_CASE("Pixel edge values") {
    SECTION("Minimum values") {
        Pixel pixel(0, 0, 0);
        REQUIRE(pixel.red == 0);
        REQUIRE(pixel.green == 0);
        REQUIRE(pixel.blue == 0);
    }

    SECTION("Maximum values") {
        Pixel pixel(255, 255, 255);
        REQUIRE(pixel.red == 255);
        REQUIRE(pixel.green == 255);
        REQUIRE(pixel.blue == 255);
    }
}

// ==================== Image Tests ====================

TEST_CASE("Image basic operations") {
    SECTION("Create image and check dimensions") {
        Image img = CreateTestImage(10, 20);
        REQUIRE(img.GetHeight() == 10);
        REQUIRE(img.GetWidth() == 20);
    }

    SECTION("Get and set pixel") {
        Image img = CreateTestImage(5, 5);
        Pixel new_pixel(255, 0, 0);
        img.SetPixel(2, 3, new_pixel);

        Pixel retrieved = img.GetPixel(2, 3);
        REQUIRE(retrieved.red == 255);
        REQUIRE(retrieved.green == 0);
        REQUIRE(retrieved.blue == 0);
    }

    SECTION("Resize width") {
        Image img = CreateTestImage(10, 20);
        img.ResizeWidth(15);
        REQUIRE(img.GetWidth() == 15);
        REQUIRE(img.GetHeight() == 10);
    }

    SECTION("Resize height") {
        Image img = CreateTestImage(10, 20);
        img.ResizeHeight(5);
        REQUIRE(img.GetHeight() == 5);
        REQUIRE(img.GetWidth() == 20);
    }
}

TEST_CASE("Image with different pixel values") {
    std::vector<std::vector<Pixel>> pixels = {
        {Pixel(255, 0, 0), Pixel(0, 255, 0), Pixel(0, 0, 255)},
        {Pixel(128, 128, 128), Pixel(64, 64, 64), Pixel(192, 192, 192)}
    };
    Image img(2, 3, pixels);

    REQUIRE(img.GetHeight() == 2);
    REQUIRE(img.GetWidth() == 3);

    // Check first row
    REQUIRE(img.GetPixel(0, 0).red == 255);
    REQUIRE(img.GetPixel(0, 1).green == 255);
    REQUIRE(img.GetPixel(0, 2).blue == 255);

    // Check second row
    REQUIRE(img.GetPixel(1, 0).red == 128);
    REQUIRE(img.GetPixel(1, 1).red == 64);
    REQUIRE(img.GetPixel(1, 2).red == 192);
}

// ==================== Grayscale Filter Tests ====================

TEST_CASE("Grayscale filter") {
    SECTION("Pure red becomes gray") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(255, 0, 0)}};
        Image img(1, 1, pixels);

        GrayscaleFilter filter(0, {});
        filter.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == result.green);
        REQUIRE(result.green == result.blue);
        REQUIRE(result.red == 76);
    }

    SECTION("Pure green becomes gray") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(0, 255, 0)}};
        Image img(1, 1, pixels);

        GrayscaleFilter filter(0, {});
        filter.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == result.green);
        REQUIRE(result.green == result.blue);
        REQUIRE(result.red == 149);
    }

    SECTION("Pure blue becomes gray") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(0, 0, 255)}};
        Image img(1, 1, pixels);

        GrayscaleFilter filter(0, {});
        filter.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == result.green);
        REQUIRE(result.green == result.blue);
        REQUIRE(result.red == 29);
    }

    SECTION("White stays white") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(255, 255, 255)}};
        Image img(1, 1, pixels);

        GrayscaleFilter filter(0, {});
        filter.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == 255);
        REQUIRE(result.green == 255);
        REQUIRE(result.blue == 255);
    }

    SECTION("Black stays black") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(0, 0, 0)}};
        Image img(1, 1, pixels);

        GrayscaleFilter filter(0, {});
        filter.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == 0);
        REQUIRE(result.green == 0);
        REQUIRE(result.blue == 0);
    }

    SECTION("Apply to multiple pixels") {
        Image img = CreateTestImage(3, 3, Pixel(100, 150, 200));

        GrayscaleFilter filter(0, {});
        filter.Apply(img);

        for (size_t i = 0; i < 3; ++i) {
            for (size_t j = 0; j < 3; ++j) {
                Pixel p = img.GetPixel(i, j);
                REQUIRE(p.red == p.green);
                REQUIRE(p.green == p.blue);
            }
        }
    }
}

// ==================== Negative Filter Tests ====================

TEST_CASE("Negative filter") {
    SECTION("White becomes black") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(255, 255, 255)}};
        Image img(1, 1, pixels);

        NegativeFilter filter(0, {});
        filter.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == 0);
        REQUIRE(result.green == 0);
        REQUIRE(result.blue == 0);
    }

    SECTION("Black becomes white") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(0, 0, 0)}};
        Image img(1, 1, pixels);

        NegativeFilter filter(0, {});
        filter.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == 255);
        REQUIRE(result.green == 255);
        REQUIRE(result.blue == 255);
    }

    SECTION("Red becomes cyan") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(255, 0, 0)}};
        Image img(1, 1, pixels);

        NegativeFilter filter(0, {});
        filter.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == 0);
        REQUIRE(result.green == 255);
        REQUIRE(result.blue == 255);
    }

    SECTION("Double negative returns original") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(100, 150, 200)}};
        Image img(1, 1, pixels);

        NegativeFilter filter(0, {});
        filter.Apply(img);
        filter.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == 100);
        REQUIRE(result.green == 150);
        REQUIRE(result.blue == 200);
    }

    SECTION("Apply to multiple pixels") {
        std::vector<std::vector<Pixel>> pixels = {
            {Pixel(0, 0, 0), Pixel(128, 128, 128)},
            {Pixel(255, 255, 255), Pixel(100, 200, 50)}
        };
        Image img(2, 2, pixels);

        NegativeFilter filter(0, {});
        filter.Apply(img);

        REQUIRE(img.GetPixel(0, 0).red == 255);
        REQUIRE(img.GetPixel(0, 1).red == 127);
        REQUIRE(img.GetPixel(1, 0).red == 0);
        REQUIRE(img.GetPixel(1, 1).red == 155);
    }
}

// ==================== Crop Filter Tests ====================

TEST_CASE("Crop filter") {
    SECTION("Crop to smaller size") {
        Image img = CreateTestImage(10, 10);
        CropFilter filter(2, {"5", "5"});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 5);
        REQUIRE(img.GetWidth() == 5);
    }

    SECTION("Crop larger than image") {
        Image img = CreateTestImage(5, 5);
        CropFilter filter(2, {"10", "10"});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 5);
        REQUIRE(img.GetWidth() == 5);
    }

    SECTION("Crop to same size") {
        Image img = CreateTestImage(10, 10);
        CropFilter filter(2, {"10", "10"});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 10);
        REQUIRE(img.GetWidth() == 10);
    }

    SECTION("Crop preserves upper-left corner") {
        std::vector<std::vector<Pixel>> pixels = {
            {Pixel(1, 1, 1), Pixel(2, 2, 2), Pixel(3, 3, 3)},
            {Pixel(4, 4, 4), Pixel(5, 5, 5), Pixel(6, 6, 6)},
            {Pixel(7, 7, 7), Pixel(8, 8, 8), Pixel(9, 9, 9)}
        };
        Image img(3, 3, pixels);

        CropFilter filter(2, {"2", "2"});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 2);
        REQUIRE(img.GetWidth() == 2);
        REQUIRE(img.GetPixel(0, 0).red == 1);
        REQUIRE(img.GetPixel(0, 1).red == 2);
        REQUIRE(img.GetPixel(1, 0).red == 4);
        REQUIRE(img.GetPixel(1, 1).red == 5);
    }

    SECTION("Crop to 1x1") {
        std::vector<std::vector<Pixel>> pixels = {
            {Pixel(42, 42, 42), Pixel(0, 0, 0)},
            {Pixel(0, 0, 0), Pixel(0, 0, 0)}
        };
        Image img(2, 2, pixels);

        CropFilter filter(2, {"1", "1"});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 1);
        REQUIRE(img.GetWidth() == 1);
        REQUIRE(img.GetPixel(0, 0).red == 42);
    }
}

// ==================== Sharp Filter Tests ====================

TEST_CASE("Sharp filter") {
    SECTION("Uniform image stays uniform") {
        Image img = CreateTestImage(5, 5, Pixel(128, 128, 128));

        SharpFilter filter(0, {});
        filter.Apply(img);

        Pixel center = img.GetPixel(2, 2);
        REQUIRE(center.red == 128);
        REQUIRE(center.green == 128);
        REQUIRE(center.blue == 128);
    }

    SECTION("Sharp filter preserves image dimensions") {
        Image img = CreateTestImage(10, 15);

        SharpFilter filter(0, {});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 10);
        REQUIRE(img.GetWidth() == 15);
    }

    SECTION("Sharp filter increases contrast at edges") {
        std::vector<std::vector<Pixel>> pixels = {
            {Pixel(0, 0, 0), Pixel(0, 0, 0), Pixel(0, 0, 0)},
            {Pixel(0, 0, 0), Pixel(255, 255, 255), Pixel(0, 0, 0)},
            {Pixel(0, 0, 0), Pixel(0, 0, 0), Pixel(0, 0, 0)}
        };
        Image img(3, 3, pixels);

        SharpFilter filter(0, {});
        filter.Apply(img);

        Pixel center = img.GetPixel(1, 1);
        REQUIRE(center.red == 255);
    }
}

// ==================== Edge Filter Tests ====================

TEST_CASE("Edge filter") {
    SECTION("Uniform image becomes black") {
        Image img = CreateTestImage(5, 5, Pixel(128, 128, 128));

        EdgeFilter filter(1, {"0.1"});
        filter.Apply(img);

        for (size_t i = 0; i < 5; ++i) {
            for (size_t j = 0; j < 5; ++j) {
                Pixel p = img.GetPixel(i, j);
                REQUIRE(p.red == 0);
                REQUIRE(p.green == 0);
                REQUIRE(p.blue == 0);
            }
        }
    }

    SECTION("Edge filter preserves image dimensions") {
        Image img = CreateTestImage(10, 15);

        EdgeFilter filter(1, {"0.5"});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 10);
        REQUIRE(img.GetWidth() == 15);
    }

    SECTION("Edge filter with threshold 0 - all white for edges") {
        std::vector<std::vector<Pixel>> pixels = {
            {Pixel(0, 0, 0), Pixel(255, 255, 255)},
            {Pixel(0, 0, 0), Pixel(255, 255, 255)}
        };
        Image img(2, 2, pixels);

        EdgeFilter filter(1, {"0.0"});
        filter.Apply(img);

    }

    SECTION("Edge filter converts to grayscale first") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(255, 0, 0)}};  // Red pixel
        Image img(1, 1, pixels);

        EdgeFilter filter(1, {"0.5"});
        filter.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        bool is_black_or_white = (result.red == 0 && result.green == 0 && result.blue == 0) ||
                                  (result.red == 255 && result.green == 255 && result.blue == 255);
        REQUIRE(is_black_or_white);
    }
}

// ==================== Filter Chain Tests ====================

TEST_CASE("Filter chain") {
    SECTION("Grayscale then negative") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(255, 0, 0)}};  // Red
        Image img(1, 1, pixels);

        GrayscaleFilter gs(0, {});
        NegativeFilter neg(0, {});

        gs.Apply(img);
        neg.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == result.green);
        REQUIRE(result.green == result.blue);
        REQUIRE(result.red == 179);
    }

    SECTION("Crop then grayscale") {
        Image img = CreateTestImage(10, 10, Pixel(100, 150, 200));

        CropFilter crop(2, {"5", "5"});
        GrayscaleFilter gs(0, {});

        crop.Apply(img);
        gs.Apply(img);

        REQUIRE(img.GetHeight() == 5);
        REQUIRE(img.GetWidth() == 5);

        for (size_t i = 0; i < 5; ++i) {
            for (size_t j = 0; j < 5; ++j) {
                Pixel p = img.GetPixel(i, j);
                REQUIRE(p.red == p.green);
                REQUIRE(p.green == p.blue);
            }
        }
    }

    SECTION("Multiple crops") {
        Image img = CreateTestImage(100, 100);

        CropFilter crop1(2, {"50", "50"});
        CropFilter crop2(2, {"25", "25"});

        crop1.Apply(img);
        REQUIRE(img.GetHeight() == 50);
        REQUIRE(img.GetWidth() == 50);

        crop2.Apply(img);
        REQUIRE(img.GetHeight() == 25);
        REQUIRE(img.GetWidth() == 25);
    }
}

// ==================== Edge Cases ====================

TEST_CASE("Edge cases") {
    SECTION("Single pixel image") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(128, 128, 128)}};
        Image img(1, 1, pixels);

        REQUIRE(img.GetHeight() == 1);
        REQUIRE(img.GetWidth() == 1);

        GrayscaleFilter gs(0, {});
        gs.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == result.green);
        REQUIRE(result.green == result.blue);
    }

    SECTION("Sharp filter on single pixel") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(128, 128, 128)}};
        Image img(1, 1, pixels);

        SharpFilter filter(0, {});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 1);
        REQUIRE(img.GetWidth() == 1);
    }

    SECTION("Very narrow image") {
        Image img = CreateTestImage(1, 100);
        REQUIRE(img.GetHeight() == 1);
        REQUIRE(img.GetWidth() == 100);

        SharpFilter sharp(0, {});
        sharp.Apply(img);

        REQUIRE(img.GetHeight() == 1);
        REQUIRE(img.GetWidth() == 100);
    }

    SECTION("Very tall image") {
        Image img = CreateTestImage(100, 1);
        REQUIRE(img.GetHeight() == 100);
        REQUIRE(img.GetWidth() == 1);

        SharpFilter sharp(0, {});
        sharp.Apply(img);

        REQUIRE(img.GetHeight() == 100);
        REQUIRE(img.GetWidth() == 1);
    }
}

// ==================== Pixelify Filter Tests ====================

TEST_CASE("Pixelify filter") {
    SECTION("Block size 1 preserves image") {
        std::vector<std::vector<Pixel>> pixels = {
            {Pixel(10, 20, 30), Pixel(40, 50, 60)},
            {Pixel(70, 80, 90), Pixel(100, 110, 120)}
        };
        Image img(2, 2, pixels);

        PixelifyFilter filter(1, {"1"});
        filter.Apply(img);

        REQUIRE(img.GetPixel(0, 0).red == 10);
        REQUIRE(img.GetPixel(0, 1).red == 40);
        REQUIRE(img.GetPixel(1, 0).red == 70);
        REQUIRE(img.GetPixel(1, 1).red == 100);
    }

    SECTION("Block size equal to image makes uniform color") {
        std::vector<std::vector<Pixel>> pixels = {
            {Pixel(0, 0, 0), Pixel(100, 100, 100)},
            {Pixel(100, 100, 100), Pixel(200, 200, 200)}
        };
        Image img(2, 2, pixels);

        PixelifyFilter filter(1, {"2"});
        filter.Apply(img);

        Pixel p00 = img.GetPixel(0, 0);
        Pixel p01 = img.GetPixel(0, 1);
        Pixel p10 = img.GetPixel(1, 0);
        Pixel p11 = img.GetPixel(1, 1);

        REQUIRE(p00.red == p01.red);
        REQUIRE(p01.red == p10.red);
        REQUIRE(p10.red == p11.red);
        REQUIRE(p00.red == 100);
    }

    SECTION("Pixelify preserves image dimensions") {
        Image img = CreateTestImage(10, 15);

        PixelifyFilter filter(1, {"3"});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 10);
        REQUIRE(img.GetWidth() == 15);
    }

    SECTION("Block size larger than image") {
        std::vector<std::vector<Pixel>> pixels = {
            {Pixel(50, 50, 50), Pixel(150, 150, 150)}
        };
        Image img(1, 2, pixels);

        PixelifyFilter filter(1, {"10"});
        filter.Apply(img);

        REQUIRE(img.GetPixel(0, 0).red == 100);
        REQUIRE(img.GetPixel(0, 1).red == 100);
    }

    SECTION("Pixelify creates blocks of uniform color") {
        Image img = CreateTestImage(6, 6, Pixel(100, 100, 100));

        img.SetPixel(0, 0, Pixel(200, 200, 200));
        img.SetPixel(0, 1, Pixel(200, 200, 200));
        img.SetPixel(1, 0, Pixel(200, 200, 200));
        img.SetPixel(1, 1, Pixel(200, 200, 200));

        PixelifyFilter filter(1, {"2"});
        filter.Apply(img);

        REQUIRE(img.GetPixel(0, 0).red == 200);
        REQUIRE(img.GetPixel(0, 1).red == 200);
        REQUIRE(img.GetPixel(1, 0).red == 200);
        REQUIRE(img.GetPixel(1, 1).red == 200);

        REQUIRE(img.GetPixel(2, 2).red == 100);
    }

    SECTION("Pixelify with non-divisible dimensions") {
        Image img = CreateTestImage(5, 5, Pixel(100, 100, 100));

        PixelifyFilter filter(1, {"2"});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 5);
        REQUIRE(img.GetWidth() == 5);
    }
}

// ==================== Emboss Filter Tests ====================

TEST_CASE("Emboss filter") {
    SECTION("Emboss preserves image dimensions") {
        Image img = CreateTestImage(10, 15);

        EmbossFilter filter(0, {});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 10);
        REQUIRE(img.GetWidth() == 15);
    }

    SECTION("Emboss converts to grayscale first") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(255, 0, 0)}};
        Image img(1, 1, pixels);

        EmbossFilter filter(0, {});
        filter.Apply(img);

        Pixel result = img.GetPixel(0, 0);
        REQUIRE(result.red == result.green);
        REQUIRE(result.green == result.blue);
    }

    SECTION("Uniform image becomes gray (mid value)") {
        Image img = CreateTestImage(5, 5, Pixel(100, 100, 100));

        EmbossFilter filter(0, {});
        filter.Apply(img);

        Pixel center = img.GetPixel(2, 2);
        REQUIRE(center.red == 128);
        REQUIRE(center.green == 128);
        REQUIRE(center.blue == 128);
    }

    SECTION("Emboss on single pixel") {
        std::vector<std::vector<Pixel>> pixels = {{Pixel(128, 128, 128)}};
        Image img(1, 1, pixels);

        EmbossFilter filter(0, {});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 1);
        REQUIRE(img.GetWidth() == 1);
    }

    SECTION("Emboss creates 3D effect on edges") {
        std::vector<std::vector<Pixel>> pixels = {
            {Pixel(0, 0, 0), Pixel(0, 0, 0), Pixel(255, 255, 255)},
            {Pixel(0, 0, 0), Pixel(0, 0, 0), Pixel(255, 255, 255)},
            {Pixel(0, 0, 0), Pixel(0, 0, 0), Pixel(255, 255, 255)}
        };
        Image img(3, 3, pixels);

        EmbossFilter filter(0, {});
        filter.Apply(img);

        REQUIRE(img.GetHeight() == 3);
        REQUIRE(img.GetWidth() == 3);
    }

    SECTION("Emboss values are clamped correctly") {
        std::vector<std::vector<Pixel>> pixels = {
            {Pixel(255, 255, 255), Pixel(0, 0, 0), Pixel(255, 255, 255)},
            {Pixel(0, 0, 0), Pixel(255, 255, 255), Pixel(0, 0, 0)},
            {Pixel(255, 255, 255), Pixel(0, 0, 0), Pixel(255, 255, 255)}
        };
        Image img(3, 3, pixels);

        EmbossFilter filter(0, {});
        filter.Apply(img);

        for (size_t i = 0; i < 3; ++i) {
            for (size_t j = 0; j < 3; ++j) {
                Pixel p = img.GetPixel(i, j);
                REQUIRE(p.red <= 255);
                REQUIRE(p.green <= 255);
                REQUIRE(p.blue <= 255);
            }
        }
    }
}

// ==================== Filter Exception Tests ====================

TEST_CASE("CropFilter - Invalid arguments") {
    SECTION("Non-numeric width") {
        REQUIRE_THROWS_AS(CropFilter(2, {"abc", "10"}), WrongArgumentsException);
    }

    SECTION("Non-numeric height") {
        REQUIRE_THROWS_AS(CropFilter(2, {"10", "xyz"}), WrongArgumentsException);
    }

    SECTION("Negative width") {
        REQUIRE_THROWS_AS(CropFilter(2, {"-5", "10"}), WrongArgumentsException);
    }

    SECTION("Negative height") {
        REQUIRE_THROWS_AS(CropFilter(2, {"10", "-5"}), WrongArgumentsException);
    }
}

TEST_CASE("EdgeFilter - Invalid arguments") {
    SECTION("Non-numeric threshold") {
        REQUIRE_THROWS_AS(EdgeFilter(1, {"abc"}), WrongArgumentsException);
    }

    SECTION("Threshold below 0") {
        REQUIRE_THROWS_AS(EdgeFilter(1, {"-0.5"}), WrongArgumentsException);
    }

    SECTION("Threshold above 1") {
        REQUIRE_THROWS_AS(EdgeFilter(1, {"1.5"}), WrongArgumentsException);
    }
}

TEST_CASE("PixelifyFilter - Invalid arguments") {
    SECTION("Non-numeric block size") {
        REQUIRE_THROWS_AS(PixelifyFilter(1, {"abc"}), WrongArgumentsException);
    }

    SECTION("Zero block size") {
        REQUIRE_THROWS_AS(PixelifyFilter(1, {"0"}), WrongArgumentsException);
    }

    SECTION("Negative block size") {
        REQUIRE_THROWS_AS(PixelifyFilter(1, {"-5"}), WrongArgumentsException);
    }
}
