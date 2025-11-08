#include <iostream>
#include <vector>
#include <cmath>
#include <numeric>

using namespace std;
typedef long long ll;

const int MAXN = 200005;
const int LOGN = 19;
const ll MOD = 1e9 + 7;

vector<int> adj[MAXN];
int n, q;

int depth[MAXN];
int parent[MAXN];
int up[MAXN][LOGN];

ll val[MAXN];
ll subtree_sum[MAXN];
ll final_ans;
ll total_val;

void dfs1(int u, int p, int d) {
    depth[u] = d;
    parent[u] = p;
    up[u][0] = p;

    for (int i = 1; i < LOGN; ++i) {
        up[u][i] = up[up[u][i - 1]][i - 1];
    }

    for (int v : adj[u]) {
        if (v != p) {
            dfs1(v, u, d + 1);
        }
    }
}

int lca(int u, int v) {
    if (depth[u] < depth[v]) {
        swap(u, v);
    }

    for (int i = LOGN - 1; i >= 0; --i) {
        if (depth[u] - (1 << i) >= depth[v]) {
            u = up[u][i];
        }
    }

    if (u == v) {
        return u;
    }

    for (int i = LOGN - 1; i >= 0; --i) {
        if (up[u][i] != up[v][i]) {
            u = up[u][i];
            v = up[v][i];
        }
    }
    
    return up[u][0];
}

ll small_query(const vector<int>& query_nodes) {
    int k = query_nodes.size();
    if (k < 2) {
        return 0;
    }

    ll sum_v = 0;
    ll sum_v_depth = 0;
    ll sum_v2_depth = 0;

    for (int u : query_nodes) {
        ll u_l = u;
        ll d_u = depth[u];
        sum_v = (sum_v + u_l) % MOD;
        sum_v_depth = (sum_v_depth + u_l * d_u) % MOD;
        sum_v2_depth = (sum_v2_depth + (u_l * u_l % MOD) * d_u) % MOD;
    }

    ll term1 = (sum_v * sum_v_depth % MOD - sum_v2_depth + MOD) % MOD;

    ll term2_sum = 0;
    for (int i = 0; i < k; ++i) {
        for (int j = i + 1; j < k; ++j) {
            int u = query_nodes[i];
            int v = query_nodes[j];
            int lca_node = lca(u, v);
            ll depth_lca = depth[lca_node];
            
            ll pair_term = (ll)u * v % MOD;
            pair_term = (pair_term * depth_lca) % MOD;
            term2_sum = (term2_sum + pair_term) % MOD;
        }
    }

    ll term2 = (2 * term2_sum) % MOD;
    ll ans = (term1 - term2 + MOD) % MOD;
    return ans;
}

void dfs2(int u, int p) {
    subtree_sum[u] = val[u];
    for (int v : adj[u]) {
        if (v != p) {
            dfs2(v, u);
            subtree_sum[u] = (subtree_sum[u] + subtree_sum[v]) % MOD;
        }
    }

    if (p != 0) {
        ll V_sub = subtree_sum[u];
        ll V_rest = (total_val - V_sub + MOD) % MOD;
        ll contribution = (V_sub * V_rest) % MOD;
        final_ans = (final_ans + contribution) % MOD;
    }
}

ll large_query(const vector<int>& query_nodes) {
    if (query_nodes.size() < 2) {
        return 0;
    }
    
    total_val = 0;
    final_ans = 0;

    for (int u : query_nodes) {
        val[u] = u;
        total_val = (total_val + u) % MOD;
    }

    dfs2(1, 0);

    for (int u : query_nodes) {
        val[u] = 0;
    }

    return final_ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> q;

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    dfs1(1, 0, 0);

    const int BLOCK_SIZE = 110;

    for (int i = 0; i < q; ++i) {
        int k;
        cin >> k;
        vector<int> query_nodes(k);
        for (int j = 0; j < k; ++j) {
            cin >> query_nodes[j];
        }

        if (k <= BLOCK_SIZE) {
            cout << small_query(query_nodes) << "\n";
        } else {
            cout << large_query(query_nodes) << "\n";
        }
    }

    return 0;
}