#include <fstream>
#include <iostream>
#include <queue>
#include <set>
#include <string>
#include <vector>

constexpr int kPressLimit = 3;
constexpr long long kMaxDisplay = 9999;

std::vector<std::string> readButtons(const std::string& path) {
    std::ifstream file(path);
    std::vector<std::string> buttons;
    std::string label;
    while (file >> label) {
        buttons.push_back(label.substr(1, label.size() - 2));
    }
    return buttons;
}

long long toOctal(long long value) {
    long long result = 0;
    for (long long place = 1; value > 0; place *= 10) {
        result += value % 8 * place;
        value /= 8;
    }
    return result;
}

long long replaceDigits(long long value, const std::string& from, const std::string& to) {
    const std::string digits = std::to_string(value);
    std::string result;
    size_t i = 0;
    while (i < digits.size()) {
        if (digits.compare(i, from.size(), from) == 0) {
            result += to;
            i += from.size();
        } else {
            result += digits[i];
            i++;
        }
    }
    return std::stoll(result);
}

long long press(long long value, const std::string& button) {
    if (button == "bksp") {
        return value / 10;
    }
    if (button == "oct") {
        return toOctal(value);
    }
    if (button[0] == '*') {
        return value * std::stoll(button.substr(1));
    }
    if (button[0] == '/') {
        return value / std::stoll(button.substr(1));
    }
    const size_t arrow = button.find("->");
    if (arrow != std::string::npos) {
        return replaceDigits(value, button.substr(0, arrow), button.substr(arrow + 2));
    }
    if (value == 0) {
        return std::stoll(button);
    }
    return std::stoll(std::to_string(value) + button);
}

std::set<long long> reachableWithin(const std::vector<std::string>& buttons, int presses) {
    std::set<long long> seen = {0};
    std::set<long long> current = {0};
    for (int i = 0; i < presses; i++) {
        std::set<long long> next;
        for (long long value : current) {
            for (const std::string& button : buttons) {
                next.insert(press(value, button));
            }
        }
        seen.insert(next.begin(), next.end());
        current = next;
    }
    return seen;
}

std::set<long long> reachableOnDisplay(const std::vector<std::string>& buttons) {
    std::set<long long> seen = {0};
    std::queue<long long> pending;
    pending.push(0);
    while (!pending.empty()) {
        const long long value = pending.front();
        pending.pop();
        for (const std::string& button : buttons) {
            const long long next = press(value, button);
            if (next <= kMaxDisplay && seen.insert(next).second) {
                pending.push(next);
            }
        }
    }
    return seen;
}

long long sum(const std::set<long long>& values) {
    long long total = 0;
    for (long long value : values) {
        total += value;
    }
    return total;
}

int main(int argc, char* argv[]) {
    const std::vector<std::string> buttons = readButtons(argc > 1 ? argv[1] : "input");

    std::cout << "Part 1: " << sum(reachableWithin(buttons, kPressLimit)) << "\n";
    std::cout << "Part 2: " << sum(reachableOnDisplay(buttons)) << "\n";
}
