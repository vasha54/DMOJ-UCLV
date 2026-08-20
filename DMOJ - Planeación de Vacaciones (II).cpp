/**
 * DMOJ - Planeación de Vacaciones (II)
 * Temática: Grafos, centros, Floyd-Warshall, preprocesamiento
 *
 * Hay N granjas, K centros (K <= 200) y M vuelos dirigidos. Cada vuelo
 * tiene al menos un extremo centro. Se pide responder Q consultas de costo
 * mínimo entre pares de granjas.
 * 
 * Propiedad clave: no hay aristas entre dos no-centros. Por tanto, cualquier
 * camino entre centros pasa por una secuencia de centros, posiblemente usando
 * un no-centro como puente (centro -> no-centro -> centro). Así, podemos
 * construir un grafo completo de centros donde el peso de u->v es el mínimo
 * entre: vuelo directo u->v, o min sobre no-centros w de (costo u->w + costo w->v).
 * Luego Floyd-Warshall sobre los K centros da las distancias mínimas entre ellos.
 *
 * Para consultas:
 * - Si ambos son centros: respuesta directa de la matriz de distancias.
 * - Si a no es centro: su distancia a un centro x es min sobre u centro
 *   con vuelo a->u de (costo a->u + dist_centros[u][x]).
 *   Similar para b no centro con vuelos entrantes v->b.
 * - Consulta a (no centro) -> b: min sobre u (vuelo a->u) de (costo a->u + dist_centro_b[u]),
 *   donde dist_centro_b[u] es la distancia del centro u a b (precalculado).
 *
 * Complejidad: O(K^3 + M*K + Q*K) aproximadamente 8e6 + 4e6 + 1e7 = bien.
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
#define MAX_N 310
#define SHIT 500
#define MAXTREE  (MAX_N << 2)
#define MOD  1234567891LL
#define INF 1e18
#define pii pair<int,int>
#define tiib tuple<int,int,bool>
#define tiii tuple<int,int,int>
#define midle (left+right)/2   

using namespace std;
using namespace __gnu_pbds;

int mov_r[] = { 0, 0, 1,-1};
int mov_c[] = { 1,-1, 0, 0};

int N, M, K, Q;
vector<bool> is_center;
vector<int> center_id; 
vector<vector<int>> center_dist; 
vector<vector<int>> dist_no_center_to_center; 
vector<vector<int>> dist_center_to_no_center; 

struct Edge {
    int to, cost;
};

vector<vector<Edge>> adj_out; 
vector<vector<Edge>> adj_in;  

void preprocess_center_to_no() {
    for (int b = 1; b <= N; ++b) {
        if (is_center[b]) continue;
        dist_center_to_no_center[b].assign(K, INF);
        
        for (auto &e : adj_in[b]) {
            int v = e.to;
            int cost_vb = e.cost;
            int idx_v = center_id[v];
            for (int y = 0; y < K; ++y) {
                if (center_dist[y][idx_v] != INF)
                    dist_center_to_no_center[b][y] = min(dist_center_to_no_center[b][y],
                                                         center_dist[y][idx_v] + cost_vb);
            }
        }
    }
}


void preprocess_no_to_center() {
    for (int a = 1; a <= N; ++a) {
        if (is_center[a]) continue;
        dist_no_center_to_center[a].assign(K, INF);
        for (auto &e : adj_out[a]) {
            int u = e.to; 
            int cost_au = e.cost;
            int idx_u = center_id[u];
            for (int x = 0; x < K; ++x) {
                if (center_dist[idx_u][x] != INF)
                    dist_no_center_to_center[a][x] = min(dist_no_center_to_center[a][x],
                                                        cost_au + center_dist[idx_u][x]);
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
    
    cin >> N >> M >> K >> Q;
    is_center.assign(N+1, false);
    center_id.assign(N+1, -1);
    adj_out.resize(N+1);
    adj_in.resize(N+1);

    for (int i = 0; i < M; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        adj_out[u].push_back({v, w});
        adj_in[v].push_back({u, w});
    }

    vector<int> centers(K);
    for (int i = 0; i < K; ++i) {
        cin >> centers[i];
        is_center[centers[i]] = true;
        center_id[centers[i]] = i;
    }

    center_dist.assign(K, vector<int>(K, INF));
    for (int i = 0; i < K; ++i) center_dist[i][i] = 0;

    for (int u = 1; u <= N; ++u) {
        if (!is_center[u]) continue;
        int iu = center_id[u];
        for (auto &e : adj_out[u]) {
            int v = e.to;
            if (is_center[v]) {
                int iv = center_id[v];
                center_dist[iu][iv] = min(center_dist[iu][iv], e.cost);
            }
        }
    }

    for (int w = 1; w <= N; ++w) {
        if (is_center[w]) continue;
        for (auto &in_edge : adj_in[w]) {
            int u = in_edge.to;   
            if (!is_center[u]) continue; 
            int iu = center_id[u];
            int cost_uw = in_edge.cost;
            for (auto &out_edge : adj_out[w]) {
                int v = out_edge.to; 
                if (!is_center[v]) continue;
                int iv = center_id[v];
                int cost_wv = out_edge.cost;
                center_dist[iu][iv] = min(center_dist[iu][iv], cost_uw + cost_wv);
            }
        }
    }

    
    for (int k = 0; k < K; ++k)
        for (int i = 0; i < K; ++i)
            for (int j = 0; j < K; ++j)
                if (center_dist[i][k] != INF && center_dist[k][j] != INF)
                    center_dist[i][j] = min(center_dist[i][j], center_dist[i][k] + center_dist[k][j]);

    
    dist_no_center_to_center.resize(N+1);
    dist_center_to_no_center.resize(N+1);
    preprocess_no_to_center();  
    preprocess_center_to_no();  

    int possible_count = 0, total_cost = 0;

    for (int q = 0; q < Q; ++q) {
        int a, b;
        cin >> a >> b;
        int ans = INF;

        if (is_center[a] && is_center[b]) {
            ans = center_dist[center_id[a]][center_id[b]];
        } else if (!is_center[a] && is_center[b]) {
            int idx_b = center_id[b];
            if (dist_no_center_to_center[a].size() > 0)
                ans = dist_no_center_to_center[a][idx_b];
        } else if (is_center[a] && !is_center[b]) {
            int idx_a = center_id[a];
            if (dist_center_to_no_center[b].size() > 0)
                ans = dist_center_to_no_center[b][idx_a];
        } else {
            for (auto &e : adj_out[a]) {
                int u = e.to;
                if (!is_center[u]) continue;
                int idx_u = center_id[u];
                if (dist_center_to_no_center[b].size() > 0 && dist_center_to_no_center[b][idx_u] != INF)
                    ans = min(ans, e.cost + dist_center_to_no_center[b][idx_u]);
            }
        }

        if (ans != INF) {
            possible_count++;
            total_cost += ans;
        }
    }

    cout << possible_count << '\n' << total_cost << ENDL;

    return 0; 
}