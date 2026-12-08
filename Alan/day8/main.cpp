#include <fstream>
#include <iostream>
#include <string>

constexpr long long kStartShift = 100000000000000;

struct Spec {
    std::string seed;
    long long start;
    long long length;
};

Spec readSpec(const std::string& path) {
    std::ifstream file(path);
    Spec spec;
    std::string label;
    file >> label >> spec.seed;
    file >> label >> label >> spec.start;
    file >> label >> label >> spec.length;
    return spec;
}

char letterAt(const std::string& seed, long long position) {
    const long long seedSize = static_cast<long long>(seed.size());
    while (position >= seedSize) {
        long long step = 1;
        long long blockStart = seedSize;
        while (position >= blockStart + step) {
            blockStart += step;
            step++;
        }
        const long long offset = position - blockStart;
        position = 2 * (step - 1) - offset;
    }
    return seed[position];
}

std::string password(const Spec& spec, long long shift) {
    std::string result;
    for (long long i = 0; i < spec.length; i++) {
        result += letterAt(spec.seed, spec.start - 1 + shift + i);
    }
    return result;
}

int main(int argc, char* argv[]) {
    const Spec spec = readSpec(argc > 1 ? argv[1] : "input");

    std::cout << "Part 1: " << password(spec, 0) << "\n";
    std::cout << "Part 2: " << password(spec, kStartShift) << "\n";
}
