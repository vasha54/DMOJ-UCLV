/**
 * DMOJ - Hora de comer
 * Temática: Grafos, Distancia Manhattan, Camino más corto (Floyd-Warshall)
 *
 * Idea: El grupo debe viajar desde el hotel (1,1) hasta el concurso (R,C).
 * Cada vez que hayan caminado más de F pasos sin comer, deben haber pasado
 * por una subtienda. Por tanto, entre dos puntos consecutivos de comida
 * (hotel, subtiendas, concurso) la distancia Manhattan no puede superar F.
 *
 * Como el recorrido mínimo entre dos celdas sin obstáculos es la distancia
 * Manhattan, el problema se reduce a construir un grafo con:
 *   - el hotel,
 *   - todas las subtiendas,
 *   - el concurso.
 * Entre dos nodos hay una arista de peso igual a su distancia Manhattan si
 * esta distancia es <= F (es posible ir de uno a otro sin comer en el camino).
 *
 * La respuesta es el camino más corto desde el hotel hasta el concurso en ese
 * grafo. Como hay a lo sumo S + 2 <= 102 nodos, Floyd-Warshall es suficiente.
 *
 * Complejidad: O(S^3), con S <= 100.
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
#define MAX_N 200005
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2
#define OO 4000000000000000000

using namespace std;

int manhattan(pair<int,int> a, pair<int,int> b) {
    return abs(a.first - b.first) + abs(a.second - b.second);
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int R, C, F, S;
    cin >> R >> C >> F >> S;

    vector<pair<int,int>> points;
    points.push_back({1, 1});
    for (int i = 0; i < S; ++i) {
        int r, c;
        cin >> r >> c;
        points.push_back({r, c});
    }
    points.push_back({R, C}); 

    int N = points.size();
    int endNode = N - 1;

    vector<vector<long long>> dist(N, vector<long long>(N, OO));
    for (int i = 0; i < N; ++i) dist[i][i] = 0;

    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            long long d = manhattan(points[i], points[j]);
            if (d <= F) {
                dist[i][j] = dist[j][i] = d;
            }
        }
    }

    
    for (int k = 0; k < N; ++k) {
        for (int i = 0; i < N; ++i) {
            if (dist[i][k] == OO) continue;
            for (int j = 0; j < N; ++j) {
                if (dist[k][j] == OO) continue;
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }

    if (dist[0][endNode] == OO) {
        cout << -1 << ENDL;   
    } else {
        cout << dist[0][endNode] << ENDL;
    }

    return 0;
}