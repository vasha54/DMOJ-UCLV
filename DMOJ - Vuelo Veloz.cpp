/**
 * DMOJ - Vuelo Veloz
 * Temática: Física, Aritmética
 *
 * Idea: Dos ciclistas están separados por una distancia D y se mueven uno
 * hacia el otro a velocidades constantes V1 y V2. Simultáneamente, una
 * mosca sale de un ciclista a velocidad constante M, vuela hasta el otro
 * ciclista, regresa al primero, y así sucesivamente hasta que los ciclistas
 * se encuentran.
 *
 * La clave es que la mosca vuela sin detenerse durante todo el tiempo que
 * tardan los ciclistas en juntarse. Ese tiempo es:
 *      t = D / (V1 + V2)
 * Por lo tanto, la distancia total recorrida por la mosca es:
 *      distancia = F * t = M * D / (V1 + V2)
 *
 * No es necesario simular los rebotes; solo calcular ese tiempo.
 *
 * Complejidad: O(1).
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
#define MAX_N 110
#define SHIT 500
#define MAXTREE  (MAX_N << 2)
#define MOD 1000000007
#define OFFSET 200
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



signed main()
{
    PRESICION(2)
    READ_FILE
    //WRITE_FILE

    int cases;
    cin>>cases;
    while(cases--){
        double D, V1, V2, M;
        cin >> D >> V1 >> V2 >> M;
        double tiempo = D / (V1 + V2);
        double distancia_mosca = M * tiempo;
        cout << distancia_mosca << ENDL;
    }
    
    return 0; 
}