#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using Row = std::vector<double>;

constexpr double kEpsilon = 1e-9;

struct Equation {
    std::map<std::string, double> terms;
    double x = 0;
    double y = 0;
};

struct System {
    std::map<std::string, int> column;
    std::vector<Row> rows;
    std::vector<int> pivotRow;
};

Equation parseLine(std::string line) {
    for (char& ch : line) {
        if (ch == ',') {
            ch = ' ';
        }
    }
    std::istringstream stream(line);
    std::vector<std::string> words;
    std::string word;
    while (stream >> word) {
        words.push_back(word);
    }

    Equation equation;
    const std::string& name = words[0];
    if (words[2] == "at") {
        equation.terms[name] += 1;
        equation.x = std::stod(words[3]);
        equation.y = std::stod(words[4]);
    } else if (words[2] == "between") {
        equation.terms[name] += 2;
        equation.terms[words[3]] -= 1;
        equation.terms[words[5]] -= 1;
    } else {
        equation.terms[name] += 1;
        equation.terms[words[5]] -= 1;
        equation.x = std::stod(words[2]);
        equation.y = std::stod(words[3]);
    }
    return equation;
}

std::vector<Equation> readEquations(const std::string& path) {
    std::ifstream file(path);
    std::vector<Equation> equations;
    std::string line;
    while (std::getline(file, line)) {
        equations.push_back(parseLine(line));
    }
    return equations;
}

std::vector<int> reduce(std::vector<Row>& rows, int columns) {
    const int rowCount = static_cast<int>(rows.size());
    std::vector<int> pivotRow(columns, -1);
    int rank = 0;

    for (int col = 0; col < columns && rank < rowCount; col++) {
        int best = rank;
        for (int r = rank; r < rowCount; r++) {
            if (std::fabs(rows[r][col]) > std::fabs(rows[best][col])) {
                best = r;
            }
        }
        if (std::fabs(rows[best][col]) < kEpsilon) {
            continue;
        }
        std::swap(rows[best], rows[rank]);

        for (int r = 0; r < rowCount; r++) {
            if (r == rank || rows[r][col] == 0) {
                continue;
            }
            const double factor = rows[r][col] / rows[rank][col];
            for (size_t c = col; c < rows[r].size(); c++) {
                rows[r][c] -= factor * rows[rank][c];
            }
        }
        pivotRow[col] = rank++;
    }
    return pivotRow;
}

System solve(const std::vector<Equation>& equations) {
    System system;
    for (const Equation& equation : equations) {
        for (const auto& [name, coefficient] : equation.terms) {
            system.column.emplace(name, static_cast<int>(system.column.size()));
        }
    }

    const int unknowns = static_cast<int>(system.column.size());
    for (const Equation& equation : equations) {
        Row row(unknowns + 2, 0);
        for (const auto& [name, coefficient] : equation.terms) {
            row[system.column.at(name)] = coefficient;
        }
        row[unknowns] = equation.x;
        row[unknowns + 1] = equation.y;
        system.rows.push_back(row);
    }

    system.pivotRow = reduce(system.rows, unknowns);
    return system;
}

std::string locate(const System& system, const std::string& name) {
    const int unknowns = static_cast<int>(system.column.size());
    const int col = system.column.at(name);
    const Row& row = system.rows[system.pivotRow[col]];
    const long long x = std::llround(row[unknowns] / row[col]);
    const long long y = std::llround(row[unknowns + 1] / row[col]);
    return std::to_string(x) + "," + std::to_string(y);
}

int main(int argc, char* argv[]) {
    const System system = solve(readEquations(argc > 1 ? argv[1] : "input"));

    std::cout << "Part 1: " << locate(system, "SHOVEL") << "\n";
    if (system.column.count("X")) {
        std::cout << "Part 2: " << locate(system, "X") << "\n";
    }
}
