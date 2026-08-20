/**
 * DMOJ - Planificación de la valla
 * Temática: Grafos (componentes conexas) + Geometría
 *
 * Idea: Se tienen N vacas con coordenadas (x, y) y M conexiones "moo" que
 * definen redes de comunicación (componentes conexas). Se debe construir una
 * cerca rectangular con lados paralelos a los ejes que encierre completamente
 * al menos una red moo. Se busca el mínimo perímetro posible.
 *
 * Para cada componente conexa, el rectángulo de menor perímetro que la
 * contiene está dado por los valores extremos de sus puntos:
 *   perímetro = 2 * (max_x - min_x) + 2 * (max_y - min_y).
 * Si la componente tiene un solo punto, el perímetro es 0 (rectángulo de
 * ancho 0 y largo 0), lo cual es válido según el enunciado.
 *
 * El algoritmo:
 * 1. Leer coordenadas y construir el grafo con listas de adyacencia.
 * 2. Recorrer todas las vacas; al encontrar una no visitada, lanzar un BFS
 *    para recorrer toda su componente y calcular mínimos y máximos de X e Y.
 * 3. Calcular el perímetro de esa componente y actualizar el mínimo global.
 * 4. Imprimir el menor perímetro encontrado.
 *
 * Complejidad: O(N + M). N, M ≤ 100 000 (según límites típicos de USACO).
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

struct Nodes{
    int x,y;
    vector<int> neighborns;
    bool visit;
};

int nnodes, npaths, a, b, answer;

Nodes graphs[MAX_N];

int search_perimeter(int node){
    int max_x = LONG_MIN;
    int max_y = LONG_MIN;
    int min_x = LONG_MAX;
    int min_y = LONG_MAX;

    graphs[node].visit = true;

    queue<int> bfs;

    bfs.push(node);

    while(!bfs.empty()){
        node = bfs.front();
        bfs.pop();
        max_x = max(max_x,graphs[node].x);
        min_x = min(min_x,graphs[node].x);
        max_y = max(max_y,graphs[node].y);
        min_y = min(min_y,graphs[node].y);

        for(auto neigborn : graphs[node].neighborns){
            if(!graphs[neigborn].visit){
                graphs[neigborn].visit = true;
                bfs.push(neigborn);
            }
        }
    }
    return 2*(max_x-min_x)+2*(max_y-min_y);
}

signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    
    cin>>nnodes>>npaths;

    for(int i=1;i<=nnodes;i++){
        cin>>graphs[i].x>>graphs[i].y;
        graphs[i].visit = false;
    }

    for(int i=0;i<npaths;i++){
        cin>>a>>b;
        graphs[a].neighborns.push_back(b);
        graphs[b].neighborns.push_back(a);
    }

    answer = LONG_MAX;

    for(int i=1;i<=nnodes;i++){
        if(!graphs[i].visit){
            int tmp = search_perimeter(i);
            answer = min(answer,tmp);
        }
    }

    cout<<answer<<ENDL;
    
    return 0; 
}