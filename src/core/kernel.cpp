#include "core/kernel.h"
#include "core/image.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

Kernel load_kernel(const string& kernel_name) {
    ifstream archive(kernel_name);
    if (!archive.is_open()) return {};

    int u = 0, v = 0;
    if (!(archive >> v >> u) || v <= 0 || u <= 0) return {};

    Kernel k;
    k.width = u;
    k.height = v;
    k.data.assign(v, vector<float>(u));
    for (int i = 0; i < v; i++) {
        for (int j = 0; j < u; j++) {
            if (!(archive >> k.data[i][j])) return {};
        }
    }
    return k;
}

Kernel make_kernel(int width, int height) {
    if (width <= 0 || height <= 0) {
        cout << "Error: kernel dimensions must be positive" << endl;
        return {};
    }

    Kernel k;
    k.width = width;
    k.height = height;
    k.data.assign(height, vector<float>(width));
    for (int v = 0; v < height; v++) {
        for (int u = 0; u < width; u++) {
            cout << u + 1 << "x" << v + 1 << ": " << endl;
            if (!(cin >> k.data[v][u])) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Error: invalid kernel value" << endl;
                return {};
            }
        }
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return k;
}

Image apply_kernel(const Image& img, const Kernel& k, int flag, int maxVal) { // flag: -1 = all rgb layers, 0 = r, 1 = g, 2 = b
    if (img.data.empty() || img.width <= 0 || img.height <= 0 ||
        k.data.empty() || k.width <= 0 || k.height <= 0) {
        return {};
    }

    int effectiveMaxVal = (maxVal > 0) ? maxVal : img.maxVal;

    Image new_img;
    new_img.width = img.width;
    new_img.height = img.height;
    new_img.maxVal = effectiveMaxVal;
    new_img.data.assign(img.height, vector<Pixel>(img.width, {0, 0, 0}));

    int h_offset = k.width / 2;
    int v_offset = k.height / 2;

    for (int i = 0; i < new_img.height; i++) {
        for (int j = 0; j < new_img.width; j++) {
            float sumR = 0.0f, sumG = 0.0f, sumB = 0.0f;
            for (int v = 0; v < k.height; v++) {
                for (int u = 0; u < k.width; u++) {
                    int iy = clamp(i + v - v_offset, 0, img.height - 1);
                    int ix = clamp(j + u - h_offset, 0, img.width - 1);
                    float weight = k.data[k.height - 1 - v][k.width - 1 - u];
                    if (flag == -1 || flag == 0) sumR += weight * img.data[iy][ix].r;
                    if (flag == -1 || flag == 1) sumG += weight * img.data[iy][ix].g;
                    if (flag == -1 || flag == 2) sumB += weight * img.data[iy][ix].b;
                }
            }
            if (flag == -1 || flag == 0) new_img.data[i][j].r = clamp(static_cast<int>(lround(sumR)), 0, effectiveMaxVal);
            if (flag == -1 || flag == 1) new_img.data[i][j].g = clamp(static_cast<int>(lround(sumG)), 0, effectiveMaxVal);
            if (flag == -1 || flag == 2) new_img.data[i][j].b = clamp(static_cast<int>(lround(sumB)), 0, effectiveMaxVal);
        }
    }
    return new_img;
}
