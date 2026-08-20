/**
 * DMOJ - Cueva del Tesoro
 * Temática: Árboles, Recorrido, BFS/DFS
 *
 * Idea: Se tiene un árbol binario con N pasajes (nodos) numerados 1..N,
 * enraizado en el pasaje 1 (la entrada). El mapa proporciona S líneas,
 * cada una con un pasaje a y sus dos bifurcaciones b y c. El tesoro se
 * encuentra en el pasaje T. Debemos encontrar la ruta desde 1 hasta T
 * y la cantidad de pasajes recorridos (contando ambos extremos).
 *
 * Solución:
 * 1. Leer N, S, T.
 * 2. Leer las S líneas: para cada a, b, c, guardar b y c como hijos
 *    de a, y también registrar a como padre de b y c en un arreglo parent[].
 * 3. Partiendo de T, seguir la cadena de parent[] hasta llegar a 1
 *    (la raíz no tiene padre). Almacenar los nodos visitados.
 * 4. Invertir la secuencia obtenida para obtener el camino de 1 a T.
 * 5. La distancia es el tamaño de esta secuencia. Imprimir la distancia
 *    y luego la secuencia de pasajes.
 *
 * Complejidad: O(N) en tiempo y O(N) en espacio.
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

int parent[MAX_N];

signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE

    int N, S, T;
    cin >> N >> S >> T;
    
    int a, b, c;
    memset(parent, 0, sizeof(parent));

    for (int i = 0; i < S; ++i) {
        cin >> a >> b >> c;
        parent[b] = a;
        parent[c] = a;
    }
    
    vector<int> path;
    int curr = T;
    while (curr != 0) {
        path.push_back(curr);
        curr = parent[curr];
    }
    reverse(path.begin(), path.end());

    cout << path.size() << '\n';
    for (size_t i = 0; i < path.size(); ++i) {
        if (i > 0) cout << ENDL;
        cout << path[i];
    }
    cout << ENDL;
    
    return 0; 
}