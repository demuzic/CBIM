#pragma once
#include "image.h"
#include <vector>
#include <string>

struct Kernel {
    int width = 0;
    int height = 0;
    std::vector<std::vector<float>> data;
};

Kernel load_kernel(const std::string& kernel_name);
Kernel make_kernel(int width, int height);
Image apply_kernel(const Image& img, const Kernel& k, int flag, int maxVal = -1);
