#include <array>
#include <fstream>
#include <iostream>
#include <string>

const std::string kColors = "roygbv";
constexpr int kColorCount = 6;

int colorIndex(char color) {
    return static_cast<int>(kColors.find(color));
}

int stepsBetween(int from, int to) {
    return (to - from + kColorCount - 1) % kColorCount + 1;
}

long long totalDistance(const std::string& program) {
    long long total = 0;
    int position = 0;
    for (char color : program) {
        const int next = colorIndex(color);
        total += stepsBetween(position, next);
        position = next;
    }
    return total;
}

long long longestDistance(const std::string& program) {
    std::array<int, kColorCount> remaining{};
    for (char color : program) {
        remaining[colorIndex(color)]++;
    }

    long long total = 0;
    int position = 0;
    for (size_t i = 0; i < program.size(); i++) {
        for (int distance = kColorCount; distance >= 1; distance--) {
            const int next = (position + distance) % kColorCount;
            if (remaining[next] > 0) {
                remaining[next]--;
                total += distance;
                position = next;
                break;
            }
        }
    }
    return total;
}

int main(int argc, char* argv[]) {
    std::ifstream file(argc > 1 ? argv[1] : "input");
    std::string program;
    file >> program;

    std::cout << "Part 1: " << totalDistance(program) << "\n";
    std::cout << "Part 2: " << longestDistance(program) << "\n";
}
