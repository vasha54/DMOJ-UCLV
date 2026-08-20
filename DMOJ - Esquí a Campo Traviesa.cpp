/**
 * DMOJ - Esquí a Campo Traviesa
 * Temática: Búsqueda binaria + BFS / Union-Find
 *
 * Idea: Dada una cuadrícula M×N de alturas y un subconjunto de celdas
 * designadas como "waypoints", encontrar el mínimo D tal que todos los
 * waypoints estén conectados por caminos que solo avancen entre celdas
 * adyacentes (N, S, E, O) si la diferencia de alturas ≤ D.
 *
 * Se utiliza búsqueda binaria sobre D (0 … 1e9). Para un D fijo:
 *   1. Elegir un waypoint de partida (cualquiera).
 *   2. BFS (o DFS) desde esa celda, visitando todas las celdas alcanzables
 *      con diferencias ≤ D.
 *   3. Verificar si todos los waypoints fueron visitados.
 * Si es posible, D es factible; se busca uno menor. Si no, se aumenta D.
 *
 * Complejidad: O(MN log(max_height)). Con M,N ≤ 500 (~2.5e5 celdas) y
 * log(1e9) ≈ 30, el tiempo es ~7.5e6 operaciones, bien dentro de límites.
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
#define MAX_N 510
#define SHIT 500
#define MAXTREE  (MAX_N << 2)
#define MOD 1000000000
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

int M, N;
int height[MAX_N][MAX_N];
bool waypoint[MAX_N][MAX_N];
vector<pii> waypoints;

bool can(int D) {
    if (waypoints.empty()) return true;
    vector<vector<bool>> vis(M, vector<bool>(N, false));
    queue<pii> q;
    q.push(waypoints[0]);
    vis[waypoints[0].first][waypoints[0].second] = true;
    int visited_waypoints = 0;

    while (!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        if (waypoint[r][c]) visited_waypoints++;
        if (visited_waypoints == (int)waypoints.size()) return true;

        for (int d = 0; d < 4; ++d) {
            int nr = r + mov_r[d], nc = c + mov_c[d];
            if (nr >= 0 && nr < M && nc >= 0 && nc < N && !vis[nr][nc]) {
                if (abs(height[r][c] - height[nr][nc]) <= D) {
                    vis[nr][nc] = true;
                    q.push({nr, nc});
                }
            }
        }
    }
    return visited_waypoints == (int)waypoints.size();
}

signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    
    cin >> M >> N;
    for (int i = 0; i < M; ++i)
        for (int j = 0; j < N; ++j)
            cin >> height[i][j];

    for (int i = 0; i < M; ++i)
        for (int j = 0; j < N; ++j) {
            int val; cin >> val;
            waypoint[i][j] = (val == 1);
            if (waypoint[i][j]) waypoints.push_back({i, j});
        }

    int lo = 0, hi = 1e9, ans = hi;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (can(mid)) {
            ans = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    cout << ans << ENDL;
    
    return 0; 
}