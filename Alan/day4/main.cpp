#include <fstream>
#include <iostream>
#include <string>
#include <vector>

constexpr char kUnknown = '?';

std::vector<std::string> readBarcodes(const std::string& path) {
    std::ifstream file(path);
    std::vector<std::string> barcodes;
    std::string barcode;
    while (file >> barcode) {
        barcodes.push_back(barcode);
    }
    return barcodes;
}

bool fitsPattern(const std::string& barcode, size_t length) {
    std::string pattern(length, kUnknown);
    for (size_t i = 0; i < barcode.size(); i++) {
        const char color = barcode[i];
        char& slot = pattern[i % length];
        if (color == kUnknown) {
            continue;
        }
        if (slot == kUnknown) {
            slot = color;
        } else if (slot != color) {
            return false;
        }
    }
    return true;
}

size_t fewestInstructions(const std::string& barcode) {
    size_t length = 1;
    while (length < barcode.size() && !fitsPattern(barcode, length)) {
        length++;
    }
    return length;
}

int main(int argc, char* argv[]) {
    const std::vector<std::string> barcodes = readBarcodes(argc > 1 ? argv[1] : "input");

    size_t total = 0;
    std::string combined;
    for (const std::string& barcode : barcodes) {
        total += fewestInstructions(barcode);
        combined += barcode;
    }

    std::cout << "Part 1: " << total << "\n";
    std::cout << "Part 2: " << fewestInstructions(combined) << "\n";
}
