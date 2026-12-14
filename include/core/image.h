#pragma once
#include <vector>
#include <string>
#include "pixel.h"

struct Image {
    int maxVal = 255;
    int width = 0;
    int height = 0;
    std::vector<std::vector<Pixel>> data;
};

Image load_image(const std::string& image_name);
void make_ppm(const Image& img, const std::string& filename);
Image create_image_by_layer(const Image& R, const Image& G, const Image& B);
