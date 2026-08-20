/**
 * DMOJ - Vacas de fiesta
 * Temática: Búsqueda en anchura (BFS) sobre grafo lineal
 *
 * Idea: Se tiene una línea recta con N granjas numeradas de 1 a N. El auto
 * de las vacas, al dar un cambio de velocidad, avanza R posiciones hacia
 * delante o retrocede C posiciones hacia atrás (siempre que no se salga de
 * la carretera). Empezando en la granja A, se desea llegar a la granja B
 * con la mínima cantidad de cambios de velocidad. Si no es posible, se debe
 * imprimir "NUNCA".
 *
 * Esto se modela como un BFS sobre un grafo unidimensional de 1..N. Cada
 * nodo i tiene aristas a i+R (si i+R ≤ N) y a i-C (si i-C ≥ 1), ambas con
 * costo 1 (un cambio). Se inicializa la distancia de A en 0 y se usa una cola
 * para propagar. Al final, si la distancia a B es infinita, no hay ruta.
 *
 * Complejidad: O(N) por escenario. Con N ≤ 10^6 en total entre todos los
 * casos, el uso de BFS es suficiente.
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
#define MAX_N 1000010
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

enum Direction {SOUTH, WEST, EAST, NORTH};

int mov_r[] = { 0, 0, 1,-1};
int mov_c[] = { 1,-1, 0, 0};

int MATRIX [MAX_N];


signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    
    int cases, A, B, N, C, R;
    cin>>cases;
    while(cases--) {
        fill(MATRIX,MATRIX+MAX_N,LONG_MAX);
        cin>>N>>R>>C>>A>>B;

        MATRIX[A] = 0;
        queue<pii> bfs;
        bfs.push({A,0});

        while(!bfs.empty()) {
            auto it = bfs.front();
            bfs.pop();
            if(it.first+R <= N && MATRIX[it.first+R] > it.second + 1 ){
                MATRIX[it.first+R] = it.second + 1;
                bfs.push({it.first+R,it.second + 1});
            }
            if(it.first-C >= 1 && MATRIX[it.first-C] > it.second + 1 ){
                MATRIX[it.first-C] = it.second + 1;
                bfs.push({it.first-C,it.second + 1});
            }
        }

        if (MATRIX[B]==LONG_MAX) cout<< "NUNCA" <<ENDL;
        else cout<< MATRIX[B] <<ENDL;
    }
    
    return 0; 
}