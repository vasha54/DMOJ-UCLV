/**
 * DMOJ - Espiral de Bronce
 * Temática: Ad-Hoc, Simulación
 *
 * Idea: Llenar una matriz cuadrada de N x N con los números del 1 al N²
 * siguiendo un recorrido en espiral en el sentido de las manecillas del reloj,
 * comenzando en la esquina superior izquierda (1,1) y avanzando hacia el este.
 *
 * Se inicializa la matriz con -1 para marcar celdas vacías. Se mantiene una
 * variable 'step' que se incrementa cada vez que se coloca un número, y una
 * variable 'walk' que indica la dirección actual (EAST, SOUTH, WEST, NORTH).
 * En cada iteración:
 *   - Si la celda actual está vacía, se asigna el número actual y step++.
 *   - Si no, se intenta avanzar en la dirección actual. Si la siguiente celda
 *     es válida (dentro de límites y vacía), se mueve a ella.
 *   - Si no se puede avanzar (fuera de la matriz o celda ya llena), se cambia
 *     a la siguiente dirección en el sentido horario.
 * El proceso se repite hasta llenar las N² celdas. Finalmente se imprime la
 * matriz con el formato requerido (espacios entre números en cada fila).
 *
 * Complejidad: O(N²) en tiempo y espacio. Para N ≤ 760 funciona sin problemas.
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
#define MAX_N 760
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

int MATRIX [MAX_N][MAX_N];


signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    
    int N;
    cin >> N;

    for(int i=1;i<=N;i++)
        for(int j=1;j<=N;j++)
            MATRIX[i][j] = -1;

    int step = 1, r=1, c=1;
    Direction walk = EAST;

    while(step <= N*N){

        if(MATRIX[r][c]==-1){
            MATRIX[r][c] = step++;
        }else if(walk == EAST &&  c+1 <= N && MATRIX[r][c+1] == -1){
            c++;
        }else if(walk == EAST && (c+1 > N || MATRIX[r][c+1] != -1 )){
            walk = SOUTH;
        }else if(walk == SOUTH && r+1 <= N && MATRIX[r+1][c] == -1 ){
            r++;
        }else if(walk == SOUTH && (r+1 > N || MATRIX[r+1][c] != -1)){
            walk = WEST;
        }else if(walk == WEST && c-1 >=1 && MATRIX[r][c-1] == -1){
            c--;
        }else if(walk == WEST && (c-1 < 1 || MATRIX[r][c-1] != -1)){
            walk = NORTH;
        }else if(walk == NORTH && r-1 >=1 && MATRIX[r-1][c] == -1){
            r--;
        }else if(walk == NORTH && (r-1 < 1 || MATRIX[r-1][c] != -1)){
            walk = EAST;
        }
    }

    for(int i=1;i<=N;i++){
        for(int j=1;j<=N;j++){
            cout<<MATRIX[i][j];
            if(j < N) cout<<" ";
        }
        cout<<ENDL;
    }
    
    return 0; 
}