/**
 * DMOJ - Necessary Cities
 * Temática: Teoría de grafos, Puntos de articulación (Tarjan)
 *
 * Idea: Encontrar todos los nodos cuya eliminación aumenta el número de
 * componentes conexas. Se usa DFS con d[v] (tiempo de descubrimiento) y
 * low[v] (menor tiempo alcanzable). Un nodo v no raíz es punto de
 * articulación si tiene un hijo u con low[u] >= d[v]. La raíz lo es si
 * tiene más de un hijo en el árbol DFS.
 *
 * Optimización: se usan vectores y arreglos en lugar de map para evitar
 * el factor logarítmico. El grafo se almacena como vector<vector<int>>.
 *
 * Complejidad: O(N + M) tiempo, O(N + M) espacio.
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
#define FOR(i,c) for(__typeof((c).begin())i=(c).begin();i!=(c).end();++i)
#define uint unsigned long long
#define PRINT_LINE cout<<ENDL;
#define pii pair<int,int>
#define tiii tuple<int,int,int>
#define MAX_N 200010
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2
#define OO 4000000000000000000

using namespace std;

int n, m;
vector<int> g[MAX_N];
int tin[MAX_N], low[MAX_N];
bool visited[MAX_N];
bool is_art[MAX_N];
int timer;

void dfs(int v, int parent) {
    visited[v] = true;
    tin[v] = low[v] = ++timer;
    int children = 0;
    for (int u : g[v]) {
        if (u == parent) continue;
        if (visited[u]) {
            low[v] = min(low[v], tin[u]);
        } else {
            dfs(u, v);
            low[v] = min(low[v], low[u]);
            if (low[u] >= tin[v] && parent != -1) {
                is_art[v] = true;
            }
            ++children;
        }
    }
    if (parent == -1 && children > 1) {
        is_art[v] = true;
    }
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE
    
    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int a, b;
        cin >> a >> b;
        g[a].push_back(b);
        g[b].push_back(a);
    }

    fill(visited, visited + n + 1, false);
    fill(is_art, is_art + n + 1, false);
    timer = 0;

    for (int i = 1; i <= n; ++i) {
        if (!visited[i]) dfs(i, -1);
    }

    int count = 0;
    for (int i = 1; i <= n; ++i) if (is_art[i]) ++count;

    cout << count << '\n';
    for (int i = 1; i <= n; ++i) {
        if (is_art[i]) cout << i << ' ';
    }
    cout << '\n';
    
    return 0;
}