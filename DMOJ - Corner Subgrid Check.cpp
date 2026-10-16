/**
 * DMOJ - Corner Subgrid Check
 * Temática: Búsqueda, Marcas por época, Conteo de pares
 *
 * Idea: Se debe determinar, para cada letra L, si existe un subgrid (rectángulo)
 * con altura y ancho al menos 2, cuyas cuatro esquinas tengan la letra L.
 *
 * Un subgrid con esquinas en (r1,c1), (r1,c2), (r2,c1), (r2,c2) con r1<r2 y
 * c1<c2 tiene las cuatro esquinas iguales a L si y solo si las filas r1 y r2
 * tienen la letra L en las columnas c1 y c2. Es decir, necesitamos dos filas
 * que compartan al menos dos columnas donde ambas tengan L.
 *
 * Solución:
 *   - Se mantiene una matriz `seen[c1][c2]` (con c1 < c2) que almacena la
 *     época actual (un contador que se incrementa por cada letra). Esto evita
 *     reiniciar la matriz para cada letra.
 *   - Para cada letra L:
 *       - Incrementar la época.
 *       - Para cada fila i:
 *           - Construir la lista `cols` de columnas j donde grid[i][j] == L.
 *           - Para cada par (c1, c2) con c1 < c2 en `cols`:
 *               - Si seen[c1][c2] == época, entonces el par ya apareció en
 *                 una fila anterior, por lo que existe un subgrid válido.
 *                 Devolver "YES".
 *               - Si no, marcar seen[c1][c2] = época.
 *       - Si se termina sin encontrar un par repetido, devolver "NO".
 *
 * Correctitud:
 *   Si existe un subgrid válido, hay dos filas que comparten al menos dos
 *   columnas con L. Al procesar la segunda de estas filas, el par de columnas
 *   ya habrá sido marcado por la primera fila, por lo que el algoritmo
 *   devolverá "YES". Recíprocamente, si el algoritmo devuelve "YES", es porque
 *   encontró un par de columnas que aparece en dos filas distintas, lo que
 *   implica la existencia de un subgrid válido.
 *
 * Complejidad:
 *   Para cada letra, el número total de pares procesados está acotado por
 *   O(n^2). Si no hay respuesta, cada par de columnas aparece en a lo sumo
 *   una fila, por lo que la suma de pares es <= C(n,2). Si hay respuesta, se
 *   detiene temprano al encontrar el primer par repetido, procesando a lo sumo
 *   C(n,2) pares únicos más uno. Por tanto, el costo por letra es O(n^2).
 *   El costo total es O(k * n^2). Con n <= 3000 y k <= 26, es eficiente.
 *   El espacio adicional es O(n^2) para la matriz `seen` (9 MB).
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
#define MAX_N 3000
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2
#define OO 4000000000000000000

using namespace std;

static unsigned char seen[3000][3000];

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE
    
    int n, k;
    cin >> n >> k;
    vector<string> grid(n);
    for (int i = 0; i < n; ++i) cin >> grid[i];

    memset(seen, 0, sizeof(seen));
    unsigned char epoch = 0;

    for (int letter = 0; letter < k; ++letter) {
        char c = 'A' + letter;
        ++epoch;
        bool found = false;

        for (int i = 0; i < n && !found; ++i) {
            vector<int> cols;
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == c) cols.push_back(j);
            }
            int m = cols.size();
            for (int a = 0; a < m && !found; ++a) {
                for (int b = a + 1; b < m; ++b) {
                    int c1 = cols[a], c2 = cols[b];
                    if (seen[c1][c2] == epoch) {
                        found = true;
                        break;
                    }
                    seen[c1][c2] = epoch;
                }
            }
        }
        cout << (found ? "YES" : "NO") << ENDL;
    }
    
    return 0;
}