/*
 * LCA (Lowest Common Ancestor)
 * Source:
 * https://github.com/k0mite/competitive-library/blob/main/library/tree/lcp.cpp
 *
 * Verified:
 * https://judge.yosupo.jp/submission/428910
 *
 * 0-indexed : 頂点番号 [0, n)
 * 前提：連結な無向木
 *
 * 使用方法：
 *   LCA tree(n);
 *   tree.add_edge(u, v);
 *   tree.build(root);  // クエリ前に必ず実行（デフォルトは0）
 *
 *   LCA tree(adj, root); // 既存の隣接リストから構築
 *                        // この場合はbuild不要
 *
 * 計算量：
 *   初期化・build       : O(N)
 *   add_edge            : 償却 O(1)
 *   lca                 : O(1)
 *   dist                : O(1)
 *   path_size           : O(1)
 *   is_ancestor         : O(1)
 *   on_path             : O(1)
 *   空間計算量          : O(N)
 *
 * 注意：
 *   - 辺の追加・変更後は再度buildが必要。
 *   - dep[u]は根からの深さ（根の深さは0）。
 *   - 再帰DFSを使用するため、深い木ではスタックに注意。
 *   - C++20以降に対応。
 */

struct LCA {
    vector<vector<int>> adj;
    vector<int> dep;

    explicit LCA(int n)
        : adj(n), dep(n), d(n), s(n), p(2 * n + 2) {}

    explicit LCA(const vector<vector<int>>& adj, int root = 0)
        : LCA(int(adj.size())) {
        this->adj = adj;
        build(root);
    }

    // 無向辺の追加
    void add_edge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // 前計算 O(N)
    void build(int root = 0) {
        t = 1;
        ranges::fill(s, 0);
        ranges::fill(p, -1);

        dfs(root, -1);

        for (int i = 1; i < t; i += 2) {
            int v = p[i];
            int x = s[v];
            int f = p[x];

            s[v] = (f == -1 ? 0 : s[f]) | (x & -x);
        }
    }

    // 最小共通祖先 O(1)
    int lca(int u, int v) const {
        int z = s[u] & s[v] & -high(d[u] ^ d[v]);

        auto jump = [&](int x) {
            int b = high(s[x] & ((z & -z) - 1));
            return p[(d[x] | b) & -b];
        };

        u = jump(u);
        v = jump(v);

        return d[u] < d[v] ? u : v;
    }

    // 根をrootに変更した場合のLCA O(1)
    int lca(int u, int v, int root) const {
        return lca(u, v) ^ lca(u, root) ^ lca(v, root);
    }

    // u-v間の距離（辺数）O(1)
    int dist(int u, int v) const {
        return dep[u] + dep[v] - 2 * dep[lca(u, v)];
    }

    // u-v間のパス上の頂点数 O(1)
    int path_size(int u, int v) const {
        return dist(u, v) + 1;
    }

    // uがvの祖先か（自身を含む）O(1)
    bool is_ancestor(int u, int v) const {
        return lca(u, v) == u;
    }

    // xがu-v間のパス上に存在するか O(1)
    bool on_path(int x, int u, int v) const {
        return dist(u, x) + dist(x, v) == dist(u, v);
    }

private:
    int t = 1;
    vector<int> d, s, p;

    static int high(int x) {
        return bit_floor(unsigned(x | 1));
    }

    void dfs(int u, int f) {
        p[d[u] = t] = u;
        t += 2;

        dep[u] = (f == -1 ? 0 : dep[f] + 1);

        for (int v : adj[u]) {
            if (v != f) dfs(v, u);
        }

        s[u] = t & -high(d[u] ^ t);
        p[s[u]] = f;
    }
};
