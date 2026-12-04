#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdio>
#include <numeric>

using namespace std;

struct Wormhole {
    int a, b, w;
    bool operator<(const Wormhole& other) const {
        return w > other.w; 
    }
};

struct DSU {
    vector<int> parent;
    DSU(int n) {
        parent.resize(n + 1);
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }
    void unite(int a, int b) {
        int rootA = find(a);
        int rootB = find(b);
        if (rootA != rootB) {
            parent[rootA] = rootB;
        }
    }
};

int main() {
    freopen("wormsort.in", "r", stdin);
    freopen("wormsort.out", "w", stdout);

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<int> p(n + 1);
    bool already_sorted = true;
    for (int i = 1; i <= n; ++i) {
        cin >> p[i];
        if (p[i] != i) {
            already_sorted = false;
        }
    }

    if (already_sorted) {
        cout << -1 << "\n";
        return 0;
    }

    vector<Wormhole> wormholes(m);
    for (int i = 0; i < m; ++i) {
        cin >> wormholes[i].a >> wormholes[i].b >> wormholes[i].w;
    }

    sort(wormholes.begin(), wormholes.end());

    DSU dsu(n);
    int cur_cow = 1;

    for (const auto& wh : wormholes) {
        dsu.unite(wh.a, wh.b);

        while (cur_cow <= n && dsu.find(cur_cow) == dsu.find(p[cur_cow])) {
            cur_cow++;
        }

        if (cur_cow > n) {
            cout << wh.w << "\n";
            return 0;
        }
    }

    return 0;
}