#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int INF = 1e9;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<vector<vector<int>>> adj(n + 1, vector<vector<int>>(26));
    vector<vector<bool>> direct_edge(n + 1, vector<bool>(n + 1, false));

    for (int i = 0; i < m; ++i) {
        int a, b;
        char c;
        cin >> a >> b >> c;
        int char_idx = c - 'a';

        adj[a][char_idx].push_back(b);
        adj[b][char_idx].push_back(a);
        direct_edge[a][b] = true;
        direct_edge[b][a] = true;
    }

    vector<vector<int>> dist(n + 1, vector<int>(n + 1, INF));
    queue<pair<int, int>> q;

    dist[1][n] = 0;
    q.push({1, n});

    int ans = INF;

    while (!q.empty()) {
        auto [u, v] = q.front();
        q.pop();

        int d = dist[u][v];
        if (d >= ans) continue;

        if (u == v) {
            ans = min(ans, d);
            continue;
        }

        if (direct_edge[u][v]) {
            ans = min(ans, d + 1);
        }

        for (int c = 0; c < 26; ++c) {
            if (adj[u][c].empty() || adj[v][c].empty()) continue;

            for (int nu : adj[u][c]) {
                for (int nv : adj[v][c]) {
                    if (dist[nu][nv] == INF) {
                        dist[nu][nv] = d + 2;
                        q.push({nu, nv});
                    }
                }
            }
        }
    }

    if (ans == INF) {
        cout << -1 << "\n";
    } else {
        cout << ans << "\n";
    }

    return 0;
}