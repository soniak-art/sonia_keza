#include <iostream>
#include <vector>
#include <cstdio>
#include <algorithm>

using namespace std;

struct Cow {
    long long x, y, p;
};

int dfs(int u, const vector<vector<int>>& adj, vector<bool>& visited) {
    visited[u] = true;
    int count = 1; 

    for (int v : adj[u]) {
        if (!visited[v]) {
            count += dfs(v, adj, visited);
        }
    }
    return count;
}

int main() {
    freopen("moocast.in", "r", stdin);
    freopen("moocast.out", "w", stdout);

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    if (!(cin >> n)) return 0;

    vector<Cow> cows(n);
    for (int i = 0; i < n; ++i) {
        cin >> cows[i].x >> cows[i].y >> cows[i].p;
    }

    vector<vector<int>> adj(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (i == j) continue;
            long long dx = cows[i].x - cows[j].x;
            long long dy = cows[i].y - cows[j].y;
            if (dx * dx + dy * dy <= cows[i].p * cows[i].p) {
                adj[i].push_back(j);
            }
        }
    }

    int max_reached = 0;
    for (int i = 0; i < n; ++i) {
        vector<bool> visited(n, false);
        max_reached = max(max_reached, dfs(i, adj, visited));
    }

    cout << max_reached << "\n";

    return 0;
}