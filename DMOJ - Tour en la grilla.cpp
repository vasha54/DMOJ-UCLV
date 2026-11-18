/**
 * DMOJ - Tour en la grilla
 * Temática: Grafos bipartitos, Construcción de caminos Hamiltonianos
 *
 * Idea: La grilla es un grafo bipartito (coloreamos las celdas como un tablero
 * de ajedrez). Un tour que comienza en (1,1) y termina en una celda adyacente
 * a (1,1) debe tener longitud par, pues el color de la celda final es opuesto
 * al de la inicial, y en un camino de L vértices se dan L-1 pasos, por lo que
 * L-1 debe ser impar, es decir, L par.
 *
 * - Si n*m es par (al menos una dimensión par), la cota superior es n*m y se
 *   alcanza con un camino Hamiltoniano que recorre todas las celdas.
 * - Si n*m es impar (ambas dimensiones impares), la cota superior es n*m-1
 *   (el máximo par posible), y se alcanza omitiendo la celda (n,1) y
 *   construyendo un camino que recorre todas las demás.
 *
 * Construcción:
 * 1) Si m es par (o n par, transponiendo), se baja por la primera columna
 *    hasta (n,1), se recorre en zigzag el resto de columnas dejando la fila 1
 *    para el final, se sube por la última columna y se termina en (1,2).
 * 2) Si n y m son impares, se baja por la primera columna hasta (n-1,1),
 *    se recorre el resto del tablero (columnas 2..m) en zigzag omitiendo
 *    (n,1), y se termina en (1,2).
 *
 * En ambos casos el camino es válido y alcanza la cota superior.
 *
 * Complejidad: O(n*m) en tiempo y espacio, pues se genera explícitamente el
 * tour.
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

vector<pii> buildEvenWidth(int n, int m) {
    vector<pii> path;
    
    for (int r = 1; r <= n; ++r) path.push_back({r, 1});
    
    for (int c = 2; c <= m - 1; ++c) {
        if (c % 2 == 0) {
            for (int r = n; r >= 2; --r) path.push_back({r, c});
        } else {
            for (int r = 2; r <= n; ++r) path.push_back({r, c});
        }
    }
    
    for (int r = n; r >= 1; --r) path.push_back({r, m});
    
    for (int c = m - 1; c >= 2; --c) path.push_back({1, c});
    return path;
}


vector<pii> buildOddOdd(int n, int m) {
    vector<pii> path;
    path.push_back({1, 1});
    
    for (int i = 2; i <= n - 1; ++i) path.push_back({i, 1});

    int W = m - 1; 
    vector<pii> R;

    R.push_back({n - 1, 1});
    R.push_back({n, 1});
    R.push_back({n, 2});
    R.push_back({n - 1, 2});
    for (int r = n - 2; r >= 2; r -= 2) {
        R.push_back({r, 2});
        R.push_back({r, 1});
        R.push_back({r - 1, 1});
        R.push_back({r - 1, 2});
    }

    if (W == 2) {
        R.push_back({1, 2});
        R.push_back({1, 1});
    } else {
        for (int c = 3; c <= W - 1; ++c) {
            if (c % 2 == 1) {
                for (int r = 2; r <= n; ++r) R.push_back({r, c});
            } else {
                for (int r = n; r >= 2; --r) R.push_back({r, c});
            }
        }
        for (int r = n; r >= 1; --r) R.push_back({r, W});
        
        for (int c = W - 1; c >= 1; --c) R.push_back({1, c});
    }

    for (auto &p : R) {
        path.push_back({p.first, p.second + 1});
    }
    return path;
}


signed main() {
    // OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int n, m;
    cin >> n >> m;

    vector<pii> path;

    if (n % 2 == 1 && m % 2 == 1) {
        path = buildOddOdd(n, m);
    } else {
        if (m % 2 == 0) {
            path = buildEvenWidth(n, m);
        } else {
            path = buildEvenWidth(m, n);
            for (auto &p : path) {
                swap(p.first, p.second);
            }
        }
    }

    cout << path.size() << ENDL;
    for (size_t i = 0; i < path.size(); ++i) {
        int r = path[i].first;
        int c = path[i].second;
        int num = (r - 1) * m + c;
        if (i) cout << ' ';
        cout << num;
    }
    cout << ENDL;
    
    return 0;
}