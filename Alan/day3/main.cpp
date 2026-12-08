#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

using Point = std::pair<int, int>;

constexpr int kSidesPerSquare = 4;

struct SquareCount {
    long long aligned = 0;
    long long total = 0;
};

std::vector<Point> readTrees(const std::string& path) {
    std::ifstream file(path);
    std::vector<Point> trees;
    std::string line;
    for (int row = 0; std::getline(file, line); row++) {
        for (int col = 0; col < static_cast<int>(line.size()); col++) {
            if (line[col] == '#') {
                trees.emplace_back(row, col);
            }
        }
    }
    return trees;
}

SquareCount countSquares(const std::vector<Point>& trees) {
    const std::set<Point> isTree(trees.begin(), trees.end());
    SquareCount count;

    for (const Point& a : trees) {
        for (const Point& b : trees) {
            if (a == b) {
                continue;
            }
            const int dRow = b.first - a.first;
            const int dCol = b.second - a.second;
            const Point c = {b.first - dCol, b.second + dRow};
            const Point d = {a.first - dCol, a.second + dRow};

            if (isTree.count(c) && isTree.count(d)) {
                count.total++;
                if (dRow == 0 || dCol == 0) {
                    count.aligned++;
                }
            }
        }
    }

    count.aligned /= kSidesPerSquare;
    count.total /= kSidesPerSquare;
    return count;
}

int main(int argc, char* argv[]) {
    const std::vector<Point> trees = readTrees(argc > 1 ? argv[1] : "input");
    const SquareCount count = countSquares(trees);

    std::cout << "Part 1: " << count.aligned << "\n";
    std::cout << "Part 2: " << count.total << "\n";
}
