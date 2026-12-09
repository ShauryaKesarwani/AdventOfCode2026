#include <cstdio>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <vector>

using namespace std;

pair<set<pair<int, int>>, vector<string>> gettrees() {
    ifstream file("./inputday3.txt");
    set<pair<int, int>> trees;
    vector<string> grid;
    string str;
    int x = 0, y = 0;
    // istringstream tempfile(R"(#..#
    //  .##.
    //  .##.
    //  #..#)");
    while (file >> str) {
        grid.push_back(str);
        for (const auto c : str) {
            if (c == '#') {
                // cout << format("({}, {}) ", x, y);
                // printf("(%d, %d) ", x, y);
                trees.insert({x, y});
            }
            x++;
        }
        y++;
        x = 0;
        // cout << endl;
    }
    y = 0;
    return {trees, grid};
}

int main() {
    auto [trees, grid] = gettrees();
    // cout << grid[0][1] << "\n";
    // cout << trees.count({1, 0}) << endl;
    int gridsize = grid.size();
    long long boxes = 0;
    int dx, dy, x3, x4, y3, y4;
    for (const auto &[x1, y1] : trees) {
        for (const auto &[x2, y2] : trees) {
            // printf("(%d, %d) ", x, y);
            dx = x2 - x1;
            dy = y2 - y1;
            if (dx < 1 || dy < 0) {
                continue;
            }
            // point C and D
            x3 = x2 - dy;
            y3 = y2 + dx;

            x4 = x1 - dy;
            y4 = y1 + dx;

            if (trees.count({x3, y3}) && trees.count({x4, y4})) {
                boxes++;
            }
            // printf("d=%d, x=%d, y=%d, diffx=%d, diffy=%d\n", d, x, y, gridsize - x,
            //        gridsize - y);
            // printf("%c %c %c %c\n", grid[y][x], grid[y + d][x], grid[y][x + d],
            //        grid[y + d][x + d]);
            // if (grid[y][x] == '#' && grid[y + d][x] == '#' && grid[y][x + d] == '#' &&
            //     grid[y + d][x + d] == '#') {
            //     boxes++;
            // }
            // cout << endl;
            // cout << endl;
        }
    }
    cout << boxes << endl;
    return 0;
}
