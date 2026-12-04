#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<string> grid(n);
    pair<int, int> start, end;

    for (int i = 0; i < n; ++i) {
        cin >> grid[i];
        for (int j = 0; j < m; ++j) {
            if (grid[i][j] == 'A') {
                start = {i, j};
            } else if (grid[i][j] == 'B') {
                end = {i, j};
            }
        }
    }

    vector<vector<bool>> visited(n, vector<bool>(m, false));
    vector<vector<char>> parent_dir(n, vector<char>(m, 0));

    int dr[] = {1, -1, 0, 0};
    int dc[] = {0, 0, 1, -1};
    char dir_char[] = {'D', 'U', 'R', 'L'};

    queue<pair<int, int>> q;
    q.push(start);
    visited[start.first][start.second] = true;

    bool found = false;

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        if (r == end.first && c == end.second) {
            found = true;
            break;
        }

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i];
            int nc = c + dc[i];

            if (nr >= 0 && nr < n && nc >= 0 && nc < m &&
                grid[nr][nc] != '#' && !visited[nr][nc]) {
                visited[nr][nc] = true;
                parent_dir[nr][nc] = dir_char[i];
                q.push({nr, nc});
            }
        }
    }

    if (found) {
        cout << "YES\n";
        string path;
        int curr_r = end.first;
        int curr_c = end.second;

        while (curr_r != start.first || curr_c != start.second) {
            char d = parent_dir[curr_r][curr_c];
            path.push_back(d);

            if (d == 'D') curr_r--;
            else if (d == 'U') curr_r++;
            else if (d == 'R') curr_c--;
            else if (d == 'L') curr_c++;
        }

        reverse(path.begin(), path.end());
        cout << path.length() << "\n";
        cout << path << "\n";
    } else {
        cout << "NO\n";
    }

    return 0;
}