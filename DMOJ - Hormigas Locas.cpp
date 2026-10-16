/**
 * DMOJ - Hormigas Locas
 * Temática: Árboles, XOR, Sumas prefijas, Conteo con frecuencias
 *
 * Idea: Para un árbol con pesos en las aristas, el XOR en el camino entre u y v
 * es pref[u] ^ pref[v], donde pref[x] es el XOR desde la raíz hasta x.
 * Se cuenta la frecuencia de cada valor de pref y se buscan pares que cumplan
 * pref[u] ^ pref[v] = K.
 *
 * Complejidad: O(N) esperado usando unordered_map.
 */

#include <bits/stdc++.h>

#define ENDL '\n'
#define OPTIMIZAR_IO ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define PRESICION(x) cout.setf(ios::fixed,ios::floatfield); cout.precision(x);

#ifdef LOCAL
    #define READ_FILE freopen("Input.txt","r",stdin);
    #define WRITE_FILE freopen("Output.txt","w",stdout);
#else
    #define READ_FILE
    #define WRITE_FILE
#endif
#define int long long
#define REP(x) for(int i=0;i<x;i++)
#define uint unsigned long long
#define PRINT_LINE cout<<ENDL;
#define pii pair<int,int>
#define tiii tuple<int,int,int>
#define MAX_N 200005
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2
#define OO 4000000000000000000

using namespace std;

vector<vector<pii>> adj;
vector<int> pref;


void dfs(int u, int parent, long long c_xor) {
    pref[u] = c_xor;
    for (auto [v, w] : adj[u]) {
        if (v == parent) continue;
        dfs(v, u, c_xor ^ w);
    }
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE
    int n, k, u, v, w, x, m, cntX, cntY, y , answer = 0;
    cin >> n >> k;

    adj.assign(n + 1, {});
    pref.assign(n + 1, 0);

    for (int i = 0; i < n - 1; ++i) {
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    dfs(1, 0, 0);

    vector<int> vals(pref.begin() + 1, pref.end());
    sort(vals.begin(), vals.end());
    m = vals.size();

    for (int i = 0; i < m; ) {
        x = vals[i];
        cntX = 0;
        while (i < m && vals[i] == x) {
            ++cntX;
            ++i;
        }
        y = x ^ k;
        if (x == y) {
            answer += 1LL * cntX * (cntX - 1) / 2;
        } else if (x < y) {
            auto range = equal_range(vals.begin(), vals.end(), y);
            cntY = range.second - range.first;
            answer += 1LL * cntX * cntY;
        }
    }

    cout << answer << ENDL;

    return 0;
}