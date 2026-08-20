/**
 * DMOJ - Caballeros de Ni
 * Temática: BFS multi-etapa
 *
 * Idea: Bessie (2) debe recoger una fresa (4) y llevarla a los Caballeros (3),
 * sin pisar la casilla de los Caballeros antes de tener la fresa.
 * El mapa es de H filas x W columnas (1..1000). Se puede mover en 4 dir.
 * Hay casillas transitables (0), obstáculos (1) y las mencionadas.
 * Se pide la mínima distancia total (ida + vuelta al punto de entrega).
 *
 * Se resuelve con dos BFS independientes:
 *   - BFS desde la posición inicial (2) a todas las fresas (4):
 *        se ignoran los Caballeros (3) porque no se puede pasar por ellos
 *        sin la fresa, así que se tratan como obstáculos en esta fase.
 *   - BFS desde los Caballeros (3) a todas las fresas (4):
 *        ahora sí es válido pisar cualquier casilla transitable, incluyendo
 *        la propia casilla de los Caballeros (pues ya se tiene la fresa).
 *        La posición inicial (2) y las fresas son transitables.
 * La respuesta es el mínimo, sobre todas las fresas, de
 *   dist_inicio[fresa] + dist_caballeros[fresa].
 * Se garantiza que al menos una fresa es alcanzable desde ambos extremos.
 *
 * Complejidad: O(W*H) tiempo, O(W*H) memoria.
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

int W, H;
vector<vector<int>> maps;


vector<vector<int>> bfs(int sr, int sc, bool before_strawberry) {
    vector<vector<int>> dist(H, vector<int>(W, INF));
    queue<pii> q;
    dist[sr][sc] = 0;
    q.push({sr, sc});
    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        for (int d = 0; d < 4; d++) {
            int nr = r + mov_r[d], nc = c + mov_c[d];
            if (nr < 0 || nr >= H || nc < 0 || nc >= W) 
                continue;
            if (maps[nr][nc] == 1) 
                continue;                     
            if (before_strawberry && maps[nr][nc] == 3) 
                continue; 
            if (dist[nr][nc] == INF) {
                dist[nr][nc] = dist[r][c] + 1;
                q.push({nr, nc});
            }
        }
    }
    return dist;
}

signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    
    cin >> W >> H;
    maps.assign(H, vector<int>(W));
    
    pii start, knights;
    
    vector<pii> strawberries;

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            cin >> maps[i][j];
            if (maps[i][j] == 2) start = {i, j};
            else if (maps[i][j] == 3) knights = {i, j};
            else if (maps[i][j] == 4) strawberries.push_back({i, j});
        }
    }

    auto dist_start = bfs(start.first, start.second, true);
    auto dist_knights = bfs(knights.first, knights.second, false);

    int ans = INF;
    for (auto [r, c] : strawberries) {
        if (dist_start[r][c] != INF && dist_knights[r][c] != INF) {
            ans = min(ans, dist_start[r][c] + dist_knights[r][c]);
        }
    }

    cout << ans << ENDL;

    return 0; 
}