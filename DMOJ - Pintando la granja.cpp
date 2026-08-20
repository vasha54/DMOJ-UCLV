/**
 * DMOJ - Pintando la granja
 * Temática: Programación Dinámica en Árboles
 *
 * Idea: Dado un árbol con N nodos (1..N), algunos ya pintados con uno de
 * tres colores (1,2,3). Se desea pintar los nodos restantes con esos tres
 * colores, sin que dos nodos adyacentes compartan el mismo color. Contar
 * el número de formas válidas módulo 1e9+7.
 *
 * Se usa DP en árboles:
 * - dp[u][c] = número de coloraciones del subárbol de u, asumiendo que u
 *   tiene el color c (c = 0,1,2).
 * - Si u ya está pintado de color c, solo dp[u][c] es válida (inicial 1)
 *   y las demás 0.
 * - Para cada hijo v, el color de v debe ser distinto de c, por lo que la
 *   contribución es sum_{c' != c} dp[v][c'].
 * - Transición: dp[u][c] = producto sobre hijos de (sum_{c' != c} dp[v][c']).
 * - Respuesta: (dp[1][0] + dp[1][1] + dp[1][2]) % MOD.
 *
 * Complejidad: O(N) tiempo, O(N) espacio.
 */

#include <bits/stdc++.h>
#include <bitset>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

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
#define REP(x) for(int i=1;i<=x;i++)
#define int long long
#define uint unsigned long long
#define PRINT_LINE cout<<ENDL;
#define MAX_N 100010
#define SHIT 500
#define MAXTREE  (MAX_N << 2)
#define MOD 1000000007
#define INF 1e18
#define INF_NEG -1e18
#define pii pair<int,int>
#define tiib tuple<int,int,bool>
#define tiii tuple<int,int,int>
#define midle (left+right)/2   

using namespace std;
using namespace __gnu_pbds;


int mov_r[] = { 0, 0, 1,-1};
int mov_c[] = { 1,-1, 0, 0};

int N, K;
vector<int> adj[MAX_N];
int color[MAX_N];   
int dp[MAX_N][3];

void dfs(int u, int p) {
    if (color[u] != -1) {
        for (int c = 0; c < 3; ++c) dp[u][c] = 0;
        dp[u][color[u]] = 1;
    } else {
        for (int c = 0; c < 3; ++c) dp[u][c] = 1;
    }

    for (int v : adj[u]) {
        if (v == p) continue;
        dfs(v, u);
        int sum_all = (dp[v][0] + dp[v][1] + dp[v][2]) % MOD;
        for (int c = 0; c < 3; ++c) {
            if (dp[u][c] == 0) continue;
            int valid = (sum_all - dp[v][c] + MOD) % MOD;
            dp[u][c] = (dp[u][c] * valid) % MOD;
        }
    }
}

signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    
    int x, y, c, b;

    cin >> N >> K;
    for (int i = 0; i < N - 1; ++i) {
        cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    fill(color, color + N + 1, -1);
    for (int i = 0; i < K; ++i) {
        cin >> b >> c;
        color[b] = c - 1; 
    }

    dfs(1, 0);

    int ans = (dp[1][0] + dp[1][1] + dp[1][2]) % MOD;
    cout << ans << ENDL;
    
    return 0; 
}