/**
 * DMOJ - Línea Vacuna
 * Tematica: Simulación + Deque
 *
* Idea:Se simula una fila de vacas que entran una por una en orden numérico
 * (1, 2, 3, ...) y pueden salir en grupos desde los extremos. Las operaciones
 * válidas son:
 *   A L  → nueva vaca por la izquierda (push_front)
 *   A R  → nueva vaca por la derecha (push_back)
 *   D L K → K vacas salen por la izquierda (pop_front repetido K veces)
 *   D R K → K vacas salen por la derecha (pop_back repetido K veces)
 *
 * La estructura perfecta para esta simulación es el **deque** (double-ended
 * queue), que permite inserciones y eliminaciones en ambos extremos en O(1)
 * amortizado por operación. Se mantiene un contador global 'id' que asigna
 * el número de identificación a cada vaca que llega. Como las operaciones
 * siempre son válidas (nunca se pide eliminar más vacas de las que hay en
 * ese extremo), no se requieren comprobaciones adicionales.
 *
 * Al final del proceso, se recorre el deque de izquierda a derecha y se
 * imprimen los identificadores, uno por línea.
 *
 * Complejidad: O(S) donde S ≤ 10^5, con operaciones O(1) por cada comando.
 * Espacio: O(N) para almacenar las vacas presentes en la fila.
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
#define MAX_N 1010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2

using namespace std;

// Desplazamientos en 4 direcciones
const int dr[] = {1, -1, 0, 0};
const int dc[] = {0, 0, 1, -1};



signed main() {
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE

    int noperations, id=1, K;
    deque<int> list_cows;
    char operation, side;

    cin>>noperations;
    while(noperations--)
    {
        cin>>operation;
        switch(operation)
        {
            case 'A':
                cin>>side;
                if(side == 'L') list_cows.push_front(id);
                else list_cows.push_back(id);
                id++;
            break;
            case 'D':
                cin>>side>>K;
                if(side == 'L'){
                    for(int i=0;i<K;i++) list_cows.pop_front();
                }else{
                    for(int i=0;i<K;i++) list_cows.pop_back();
                }
            break;
        }
    }

    for (auto i : list_cows) cout<<i<<ENDL;
    return 0;
}