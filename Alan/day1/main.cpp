#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using CountAndId = std::pair<int, int>;

constexpr int kPickCount = 3;

std::vector<int> readIds(const std::string& path) {
    std::ifstream file(path);
    std::vector<int> ids;
    int id;
    while (file >> id) {
        ids.push_back(id);
    }
    return ids;
}

std::vector<CountAndId> rankByCount(const std::vector<int>& ids) {
    std::map<int, int> counts;
    for (int id : ids) {
        counts[id]++;
    }

    std::vector<CountAndId> ranked;
    for (const auto& [id, count] : counts) {
        ranked.emplace_back(count, id);
    }
    std::sort(ranked.begin(), ranked.end());
    return ranked;
}

long long multiplyIds(const std::vector<CountAndId>& entries) {
    long long product = 1;
    for (const auto& entry : entries) {
        product *= entry.second;
    }
    return product;
}

int main(int argc, char* argv[]) {
    const std::string path = argc > 1 ? argv[1] : "input";
    const std::vector<CountAndId> ranked = rankByCount(readIds(path));

    const std::vector<CountAndId> rarest(ranked.begin(), ranked.begin() + kPickCount);
    const std::vector<CountAndId> commonest(ranked.end() - kPickCount, ranked.end());

    std::cout << "Part 1: " << multiplyIds(commonest) << "\n";
    std::cout << "Part 2: " << multiplyIds(rarest) << "\n";
}
