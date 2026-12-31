#include <vector>
#include <ranges>
#include <cassert>

/*
 * XOR Linked Tree
 *
 * Reference:
 * https://codeforces.com/blog/entry/135239
 *
 * 0-indexed : 頂点番号 [0, n)
 * 前提：連結な無向木、n >= 1
 *
 * 使用方法：
 *   XORLinkedTree tree(n);
 *   tree.add_edge(u, v);
 *   tree.build(root); // デフォルトは0
 *
 * 計算量：
 *   初期化・build : O(N)
 *   add_edge      : O(1)
 *   各走査・計算  : O(N)
 *   空間計算量    : O(N)
 *
 * 注意：
 *   - buildは一度だけ実行可能（破壊的処理）。
 *   - build後の辺追加は不可。
 *   - par[root] = -1
 *   - ordは子から親への順序（根を含まない）。
 *   - bottom_up / top_downの引数は(parent, child)。
 *   - 再帰なし。
 *   - C++20以降に対応。
 */

struct XORLinkedTree {
    std::vector<int> par, ord;
    int root = -1;

    explicit XORLinkedTree(int n)
        : par(n), deg(n) {
        assert(n > 0);
    }

    void add_edge(int u, int v) {
        assert(root == -1);

        ++deg[u];
        ++deg[v];

        par[u] ^= v;
        par[v] ^= u;
    }

    // 葉の削除順・親配列の構築
    void build(int r = 0) {
        assert(root == -1);

        int n = int(par.size());
        assert(0 <= r && r < n);

        root = r;
        ord.reserve(n - 1);
        deg[root] = 0;

        for (int i = 0; i < n; ++i) {
            int u = i;

            while (deg[u] == 1) {
                int p = par[u];

                ord.push_back(u);

                deg[u] = 0;
                --deg[p];
                par[p] ^= u;

                u = p;
            }
        }

        assert(int(ord.size()) == n - 1);

        par[root] = -1;

        // 不要になった次数配列を解放
        std::vector<int>().swap(deg);
    }

    // 子から親への走査
    template<class F>
    void bottom_up(F&& f) const {
        assert(root != -1);

        for (int u : ord) {
            f(par[u], u);
        }
    }

    // 親から子への走査
    template<class F>
    void top_down(F&& f) const {
        assert(root != -1);

        for (int u : ord | std::views::reverse) {
            f(par[u], u);
        }
    }

    // 部分木サイズ
    std::vector<int> subtree_size() const {
        std::vector<int> sz(par.size(), 1);

        bottom_up([&](int p, int u) {
            sz[p] += sz[u];
        });

        return sz;
    }

    // 根からの深さ
    std::vector<int> depth() const {
        std::vector<int> dep(par.size());

        top_down([&](int p, int u) {
            dep[u] = dep[p] + 1;
        });

        return dep;
    }

    // tin[u] : DFS行きがけ順での頂点uの位置
    std::vector<int> dfs_index() const {
        auto tin = subtree_size();

        top_down([&](int p, int u) {
            int size = tin[u];

            tin[u] = tin[p];
            tin[p] -= size;
        });

        for (int& x : tin) --x;

        return tin;
    }

    // order[i] : DFS行きがけ順でi番目の頂点
    std::vector<int> dfs_order() const {
        auto tin = dfs_index();

        std::vector<int> order(par.size());

        for (int u = 0; u < int(par.size()); ++u) {
            order[tin[u]] = u;
        }

        return order;
    }

private:
    std::vector<int> deg;
};
