#include "core/image.h"
#include "core/pixel.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

namespace {

void skip_ws_and_comments(istream& in) {
    while (true) {
        in >> ws;
        if (in.peek() == '#') {
            in.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            break;
        }
    }
}

bool read_ppm_int(istream& in, int& out) {
    skip_ws_and_comments(in);
    return static_cast<bool>(in >> out);
}

} // namespace

Image load_image(const string& image_name) {
    ifstream archive(image_name);
    if (!archive.is_open()) return {};

    string type;
    skip_ws_and_comments(archive);
    if (!(archive >> type) || type != "P3") return {};

    int width = 0, height = 0, maxVal = 0;
    if (!read_ppm_int(archive, width) || !read_ppm_int(archive, height) || !read_ppm_int(archive, maxVal)) {
        return {};
    }
    if (width <= 0 || height <= 0 || maxVal <= 0) return {};

    Image img;
    img.width = width;
    img.height = height;
    img.maxVal = maxVal;
    img.data.assign(height, vector<Pixel>(width));

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (!(archive >> img.data[i][j].r >> img.data[i][j].g >> img.data[i][j].b)) {
                return {};
            }
        }
    }
    return img;
}

Image create_image_by_layer(const Image& R, const Image& G, const Image& B) {
    if (R.data.empty() || G.data.empty() || B.data.empty() ||
        R.width <= 0 || R.height <= 0) {
        cout << "Error: one or more source images are empty" << endl;
        return {};
    }
    if (R.width != G.width || R.width != B.width ||
        R.height != G.height || R.height != B.height) {
        cout << "Error: source images must have the same dimensions" << endl;
        return {};
    }

    Image img;
    img.width = R.width;
    img.height = R.height;
    img.maxVal = R.maxVal;
    img.data.assign(img.height, vector<Pixel>(img.width));

    for (int i = 0; i < img.height; i++) {
        for (int j = 0; j < img.width; j++) {
            img.data[i][j].r = R.data[i][j].r;
            img.data[i][j].g = G.data[i][j].g;
            img.data[i][j].b = B.data[i][j].b;
        }
    }
    return img;
}

void make_ppm(const Image& img, const string& filename) {
    if (img.data.empty() || img.width <= 0 || img.height <= 0) {
        cout << "Error: cannot save an empty image" << endl;
        return;
    }

    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Erro ao criar o file: " << filename << endl;
        return;
    }
    file << "P3\n";
    file << img.width << " " << img.height << "\n";
    file << img.maxVal << "\n";
    for (int i = 0; i < img.height; i++) {
        for (int j = 0; j < img.width; j++) {
            file << img.data[i][j].r << " "
                 << img.data[i][j].g << " "
                 << img.data[i][j].b << " ";
        }
        file << "\n";
    }
    file.close();
    cout << "Saved: " << filename << endl;
}
