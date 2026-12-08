#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <sstream>
#include <string>
#include <vector>

using Graph = std::map<int, std::vector<int>>;

struct Cell {
    int row;
    int col;
};

struct Point {
    int x;
    int y;
};

struct Grid {
    std::map<int, Cell> cells;
    int span;
};

struct Transform {
    int a, b, c, d;
};

struct Placement {
    std::map<int, Point> anchors;
    int target;
};

const std::array<Transform, 8> kTransforms = {{
    {1, 0, 0, 1}, {0, -1, 1, 0}, {-1, 0, 0, -1}, {0, 1, -1, 0},
    {1, 0, 0, -1}, {-1, 0, 0, 1}, {0, 1, 1, 0}, {0, -1, -1, 0},
}};

const Placement kPuzzle = {{{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}}, 2026};
const Placement kExample = {{{1, {11, 20}}, {2, {10, 22}}, {3, {12, 20}}}, 7};

Graph readGraph(const std::string& path) {
    std::ifstream file(path);
    Graph graph;
    std::string line;
    while (std::getline(file, line)) {
        for (char& ch : line) {
            if (ch == '-' || ch == ',') {
                ch = ' ';
            }
        }
        std::istringstream stream(line);
        int light;
        int neighbor;
        stream >> light;
        while (stream >> neighbor) {
            graph[light].push_back(neighbor);
            graph[neighbor].push_back(light);
        }
    }
    return graph;
}

std::map<int, int> distancesFrom(const Graph& graph, int start) {
    std::map<int, int> distance = {{start, 0}};
    std::queue<int> pending;
    pending.push(start);
    while (!pending.empty()) {
        const int light = pending.front();
        pending.pop();
        for (int neighbor : graph.at(light)) {
            if (distance.emplace(neighbor, distance[light] + 1).second) {
                pending.push(neighbor);
            }
        }
    }
    return distance;
}

Grid layoutGrid(const Graph& graph) {
    std::vector<int> corners;
    for (const auto& [light, neighbors] : graph) {
        if (neighbors.size() == 2) {
            corners.push_back(light);
        }
    }

    const int origin = corners[0];
    const std::map<int, int> fromOrigin = distancesFrom(graph, origin);
    int nearest = corners[1];
    for (int corner : corners) {
        if (corner != origin && fromOrigin.at(corner) < fromOrigin.at(nearest)) {
            nearest = corner;
        }
    }
    const std::map<int, int> fromNearest = distancesFrom(graph, nearest);

    Grid grid{{}, fromOrigin.at(nearest)};
    for (const auto& [light, distance] : fromOrigin) {
        const int col = (distance - fromNearest.at(light) + grid.span) / 2;
        grid.cells[light] = {distance - col, col};
    }
    return grid;
}

int findCenter(const Grid& grid) {
    const int middle = grid.span / 2;
    for (const auto& [light, cell] : grid.cells) {
        if (cell.row == middle && cell.col == middle) {
            return light;
        }
    }
    return -1;
}

Point apply(const Transform& t, const Cell& cell) {
    return {t.a * cell.row + t.b * cell.col, t.c * cell.row + t.d * cell.col};
}

std::string locate(const Grid& grid, const Placement& placement) {
    const auto& [firstId, firstPoint] = *placement.anchors.begin();
    for (const Transform& t : kTransforms) {
        const Point base = apply(t, grid.cells.at(firstId));
        const int shiftX = firstPoint.x - base.x;
        const int shiftY = firstPoint.y - base.y;

        bool matches = true;
        for (const auto& [id, expected] : placement.anchors) {
            const Point actual = apply(t, grid.cells.at(id));
            if (actual.x + shiftX != expected.x || actual.y + shiftY != expected.y) {
                matches = false;
            }
        }

        if (matches) {
            const Point result = apply(t, grid.cells.at(placement.target));
            return std::to_string(result.x + shiftX) + "," + std::to_string(result.y + shiftY);
        }
    }
    return "not found";
}

int main(int argc, char* argv[]) {
    const Graph graph = readGraph(argc > 1 ? argv[1] : "input");
    const Grid grid = layoutGrid(graph);
    const Placement& placement = graph.count(kPuzzle.target) ? kPuzzle : kExample;

    std::cout << "Part 1: " << findCenter(grid) << "\n";
    std::cout << "Part 2: " << locate(grid, placement) << "\n";
}
