/**
 * DMOJ - Reubicación
 * Temática: Grafos, Dijkstra, TSP con K pequeño (K ≤ 5)
 *
 * Idea: Se tienen N pueblos, M caminos bidireccionales con pesos, y K
 * pueblos con mercado. GJ quiere construir su granja en un pueblo sin
 * mercado, y cada día debe visitar todos los mercados (en cualquier orden)
 * y regresar a la granja. Se busca minimizar la distancia total recorrida.
 *
 * Como K ≤ 5, se ejecuta Dijkstra desde cada mercado para obtener las
 * distancias a todos los nodos. Con las distancias entre mercados se
 * precalcula un DP de TSP: dp[mask][i][j] = mínima longitud de un camino
 * que comienza en el mercado i, termina en j, y visita exactamente los
 * mercados del conjunto mask (i, j ∈ mask).
 *
 * Para cada pueblo sin mercado u, el recorrido óptimo se calcula como:
 *   min_{i,j en todos los mercados} (dist[i][u] + dp[full][i][j] + dist[j][u])
 *
 * Se toma el mínimo entre todos los u candidatos.
 *
 * Complejidad: O(K * (N+M) log N + 2^K * K^3 + (N-K) * K^2).
 * Con K ≤ 5 y N,M ≤ 10^5 es muy eficiente.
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
#define MAX_N 110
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

int N, M, K;
vector<int> markets;           
vector<vector<pair<int,int>>> adj; 
vector<vector<int>> dist;       
int d[5][5];                   

int dp[1<<5][5][5];

void dijkstra(int src_idx, int src_node) {
    dist[src_idx].assign(N, INF);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    dist[src_idx][src_node] = 0;
    pq.push({0, src_node});
    while (!pq.empty()) {
        auto [cost, u] = pq.top(); pq.pop();
        if (cost != dist[src_idx][u]) continue;
        for (auto [v, w] : adj[u]) {
            if (dist[src_idx][v] > cost + w) {
                dist[src_idx][v] = cost + w;
                pq.push({dist[src_idx][v], v});
            }
        }
    }
}

signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE

    cin >> N >> M >> K;
    markets.resize(K);
    for (int i = 0; i < K; ++i) {
        cin >> markets[i];
        --markets[i]; 
    }

    adj.resize(N);
    for (int i = 0; i < M; ++i) {
        int u, v; int w;
        cin >> u >> v >> w;
        --u; --v;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    dist.resize(K);
    for (int i = 0; i < K; ++i) {
        dijkstra(i, markets[i]);
    }

    for (int i = 0; i < K; ++i) {
        for (int j = 0; j < K; ++j) {
            d[i][j] = dist[i][markets[j]];
        }
    }

    int fullMask = (1 << K) - 1;
    for (int mask = 0; mask <= fullMask; ++mask)
        for (int i = 0; i < K; ++i)
            for (int j = 0; j < K; ++j)
                dp[mask][i][j] = INF;

    for (int i = 0; i < K; ++i) {
        dp[1 << i][i][i] = 0;
    }

    for (int mask = 1; mask <= fullMask; ++mask) {
        int bits = __builtin_popcount(mask);
        if (bits <= 1) continue;
        for (int i = 0; i < K; ++i) {
            if (!(mask & (1 << i))) continue;
            for (int j = 0; j < K; ++j) {
                if (!(mask & (1 << j))) continue;
                if (i == j && bits > 2) continue; 
                int prevMask = mask ^ (1 << j);
                for (int k = 0; k < K; ++k) {
                    if (k == j || !(prevMask & (1 << k))) continue;
                    if (dp[prevMask][i][k] == INF) continue;
                    int cand = dp[prevMask][i][k] + d[k][j];
                    if (cand < dp[mask][i][j])
                        dp[mask][i][j] = cand;
                }
            }
        }
    }

    vector<bool> is_market(N, false);
    for (int m : markets) is_market[m] = true;

    int ans = INF;
    for (int u = 0; u < N; ++u) {
        if (is_market[u]) continue;
        int best = INF;
        for (int i = 0; i < K; ++i) {
            if (dist[i][u] == INF) continue;
            for (int j = 0; j < K; ++j) {
                if (dist[j][u] == INF || dp[fullMask][i][j] == INF) continue;
                int total = dist[i][u] + dp[fullMask][i][j] + dist[j][u];
                if (total < best) best = total;
            }
        }
        if (best < ans) ans = best;
    }

    cout << ans << ENDL;
    
    return 0; 
}