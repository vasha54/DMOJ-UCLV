/**
 * DMOJ - El Juego de la Etiqueta.
 * Temática: Grafos, BFS, Teoría de juegos
 *
 * Idea: Alice parte de la raíz 1 y Bob de x (x != 1). Bob mueve primero.
 * Cada jugador puede quedarse o moverse a un vecino. El juego termina cuando
 * Alice se mueve a la misma casilla que Bob. Alice minimiza el número de
 * movimientos; Bob lo maximiza.
 *
 * Sean:
 *   dA[v] = distancia (en aristas) de 1 a v.
 *   dB[v] = distancia (en aristas) de x a v.
 *
 * Bob puede llegar a un nodo v antes que Alice si y solo si:
 *      dB[v] < dA[v].
 * Si dB[v] >= dA[v], Alice puede interceptarlo antes o justo al llegar, por lo
 * que Bob no puede usar ese nodo para escapar.
 *
 * Para maximizar la duración, Bob elige el nodo v alcanzable con
 * dB[v] < dA[v] que maximice dA[v]. Una vez allí, Bob se queda quieto.
 * Alice necesita dA[v] movimientos para llegar. Como Bob mueve primero y luego
 * Alice, el juego dura exactamente:
 *      2 * dA[v]
 * movimientos en total (dA[v] movimientos de Bob y dA[v] de Alice).
 *
 * Por tanto, la respuesta es:
 *      2 * max{ dA[v] : dB[v] < dA[v] }.
 *
 * Complejidad: O(n) con dos BFS/DFS.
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

vector<int> graph[MAX_N];
int distA[MAX_N], distB[MAX_N];

void bfs(int src, int dist[], int n) {
    fill(dist, dist + n + 1, -1);
    queue<int> q;
    dist[src] = 0;
    q.push(src);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : graph[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int n, x;
    cin >> n >> x;

    for (int i = 0; i < n - 1; ++i) {
        int a, b;
        cin >> a >> b;
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    bfs(1, distA, n);
    bfs(x, distB, n);

    int best = 0;

    for (int v = 1; v <= n; ++v) {
        if (distB[v] < distA[v]) {
            best = max(best, distA[v]);
        }
    }

    cout << 2 * best << ENDL;

    return 0;
}