/**
 * DMOJ - Sistema distribuido
 * Temática: Grafos, Árboles, LCA (Lowest Common Ancestor)
 *
 * Idea: Cada servidor n está conectado con n + lowbit(n), donde
 * lowbit(n) = n & -n. Esto define un grafo no dirigido que resulta ser un
 * árbol (cada nodo tiene un único padre: n + lowbit(n)). Todos los nodos
 * están conectados entre sí a través de la cadena de potencias de 2, por lo
 * que siempre existe un camino entre cualquier par de servidores.
 *
 * Para encontrar la distancia mínima (número de conexiones) entre x e y,
 * basta con encontrar el ancestro común más bajo (LCA) en este árbol.
 * El algoritmo es simple: mientras x != y, avanzamos el menor de los dos
 * hacia su padre (sumándole su lowbit). Cada paso cuenta como una conexión.
 * Cuando x == y, hemos llegado al LCA y el número de pasos realizados es
 * exactamente la distancia entre x e y.
 *
 * Complejidad: O(t * log(max(x,y))). Como x,y ≤ 2^60, a lo sumo ~120 pasos
 * por consulta. Con t ≤ 3·10^5, el total es ~3.6·10^7 operaciones, muy
 * rápido.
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


signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE
    int t, x, y, ans;
    cin >> t;
    while (t--) {
        cin >> x >> y;
        ans = 0;
        while (x != y) {
            if (x < y) {
                x += x & -x;
            } else {
                y += y & -y;
            }
            ++ans;
        }
        cout << ans << ENDL;
    }
    return 0;
}