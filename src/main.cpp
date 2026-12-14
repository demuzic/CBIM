#include "core/image.h"
#include "core/kernel.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

namespace {

bool parse_int(const string& s, int& out) {
    if (s.empty()) return false;
    try {
        size_t pos = 0;
        int val = stoi(s, &pos);
        if (pos != s.size()) return false;
        out = val;
        return true;
    } catch (...) {
        return false;
    }
}

bool parse_index(const string& s, size_t limit, int& out) {
    if (!parse_int(s, out)) return false;
    return out >= 0 && static_cast<size_t>(out) < limit;
}

void print_help() {
    cout << "use \"magick imagem.png -compress none imagem.ppm\" to convert to ppm\n"
         << "load [image idx] [file name]\n"
         << "loadk [kernel idx] [file name]\n"
         << "makek [kernel idx] [u] [v]\n"
         << "drawk [kernel idx]\n"
         << "makebl [image idx] [image red idx] [image green idx] [image blue idx]\n"
         << "applyk [image idx original] [kernel idx] [image idx result] [layer: -1=RGB, 0=R, 1=G, 2=B] [optional maxVal]\n"
         << "saveppm [image idx] [filename.ppm]\n"
         << "exit | quit\n";
}

} // namespace

int main() {
    vector<Image> img(10);
    vector<Kernel> kernels(50);
    string line;

    while (getline(cin, line)) {
        stringstream ss(line);
        string command;
        if (!(ss >> command)) continue;

        if (command == "exit" || command == "quit") {
            break;
        } else if (command == "help") {
            print_help();
        } else if (command == "load") {
            string pIdx, filename;
            if (!(ss >> pIdx >> filename)) {
                cout << "Usage: load [image idx] [file name]" << endl;
                continue;
            }
            int idx = 0;
            if (!parse_index(pIdx, img.size(), idx)) {
                cout << "Invalid image index (0-" << img.size() - 1 << "): " << pIdx << endl;
                continue;
            }
            Image _image = load_image(filename);
            if (_image.data.empty()) {
                cout << "Error loading image: " << filename << endl;
                continue;
            }
            img[idx] = std::move(_image);
            cout << "loaded " << filename << " at " << idx << " position" << endl;
        } else if (command == "makek") {
            string pIdx, pW, pH;
            if (!(ss >> pIdx >> pW >> pH)) {
                cout << "Usage: makek [kernel idx] [u] [v]" << endl;
                continue;
            }
            int idx = 0, w = 0, h = 0;
            if (!parse_index(pIdx, kernels.size(), idx) || !parse_int(pW, w) || !parse_int(pH, h)) {
                cout << "Invalid arguments for makek" << endl;
                continue;
            }
            Kernel k = make_kernel(w, h);
            if (!k.data.empty()) {
                kernels[idx] = std::move(k);
            }
        } else if (command == "loadk") {
            string pIdx, filename;
            if (!(ss >> pIdx >> filename)) {
                cout << "Usage: loadk [kernel idx] [file name]" << endl;
                continue;
            }
            int idx = 0;
            if (!parse_index(pIdx, kernels.size(), idx)) {
                cout << "Invalid kernel index (0-" << kernels.size() - 1 << "): " << pIdx << endl;
                continue;
            }
            Kernel k = load_kernel(filename);
            if (k.data.empty()) {
                cout << "Error loading kernel: " << filename << endl;
                continue;
            }
            kernels[idx] = std::move(k);
            cout << "loaded kernel " << filename << " at " << idx << " position" << endl;
        } else if (command == "drawk") {
            string pIdx;
            if (!(ss >> pIdx)) {
                cout << "Usage: drawk [kernel idx]" << endl;
                continue;
            }
            int idx = 0;
            if (!parse_index(pIdx, kernels.size(), idx)) {
                cout << "Invalid kernel index (0-" << kernels.size() - 1 << "): " << pIdx << endl;
                continue;
            }
            const Kernel& _k = kernels[idx];
            if (_k.data.empty()) {
                cout << "Kernel at index " << idx << " is empty" << endl;
                continue;
            }
            for (int v = 0; v < _k.height; v++) {
                for (int u = 0; u < _k.width; u++) {
                    cout << _k.data[v][u] << " ";
                }
                cout << endl;
            }
        } else if (command == "applyk") {
            string pOrig, pKern, pDest, pLayer, pMaxVal;
            if (!(ss >> pOrig >> pKern >> pDest >> pLayer)) {
                cout << "Usage: applyk [image idx original] [kernel idx] [image idx result] [layer] [optional maxVal]" << endl;
                continue;
            }
            ss >> pMaxVal;
            int origIdx = 0, kernIdx = 0, destIdx = 0, flag = 0, maxVal = -1;
            if (!parse_index(pOrig, img.size(), origIdx) ||
                !parse_index(pKern, kernels.size(), kernIdx) ||
                !parse_index(pDest, img.size(), destIdx) ||
                !parse_int(pLayer, flag) ||
                (flag < -1 || flag > 2)) {
                cout << "Invalid arguments for applyk" << endl;
                continue;
            }
            if (!pMaxVal.empty() && (!parse_int(pMaxVal, maxVal) || maxVal <= 0)) {
                cout << "Invalid maxVal: " << pMaxVal << endl;
                continue;
            }
            if (img[origIdx].data.empty()) {
                cout << "Source image at index " << origIdx << " is empty" << endl;
                continue;
            }
            if (kernels[kernIdx].data.empty()) {
                cout << "Kernel at index " << kernIdx << " is empty" << endl;
                continue;
            }
            img[destIdx] = apply_kernel(img[origIdx], kernels[kernIdx], flag, maxVal);
        } else if (command == "makebl") {
            string pDest, pR, pG, pB;
            if (!(ss >> pDest >> pR >> pG >> pB)) {
                cout << "Usage: makebl [image idx] [image red idx] [image green idx] [image blue idx]" << endl;
                continue;
            }
            int destIdx = 0, rIdx = 0, gIdx = 0, bIdx = 0;
            if (!parse_index(pDest, img.size(), destIdx) ||
                !parse_index(pR, img.size(), rIdx) ||
                !parse_index(pG, img.size(), gIdx) ||
                !parse_index(pB, img.size(), bIdx)) {
                cout << "Invalid image index for makebl" << endl;
                continue;
            }
            Image combined = create_image_by_layer(img[rIdx], img[gIdx], img[bIdx]);
            if (!combined.data.empty()) {
                img[destIdx] = std::move(combined);
            }
        } else if (command == "saveppm") {
            string pIdx, filename;
            if (!(ss >> pIdx >> filename)) {
                cout << "Usage: saveppm [image idx] [filename.ppm]" << endl;
                continue;
            }
            int idx = 0;
            if (!parse_index(pIdx, img.size(), idx)) {
                cout << "Invalid image index (0-" << img.size() - 1 << "): " << pIdx << endl;
                continue;
            }
            make_ppm(img[idx], filename);
        } else {
            cout << "Unknown command" << endl;
        }
    }
    return 0;
}
