/**
 * DMOJ - Comida llamada Perket
 * Temática: Fuerza bruta, Máscara de bits (Bitmask)
 *
 * Idea:
 *   Se tienen n ingredientes. Para cada uno se conoce su acidez S_i y su
 *   amargor B_i. Al elegir un subconjunto no vacío de ingredientes:
 *
 *       acidez_total  = producto de las S_i elegidas
 *       amargor_total = suma de las B_i elegidas
 *
 *   y se desea minimizar:
 *
 *       | acidez_total - amargor_total |
 *
 *   Como n es pequeño (lo suficiente para recorrer 2^n subconjuntos), se
 *   representan los subconjuntos con máscaras de bits:
 *
 *       mask = 1 .. (1<<n)-1
 *
 *   El bit j encendido indica que el ingrediente j forma parte de la comida.
 *   Para cada mask se calculan el producto de acideces y la suma de amargores
 *   de los ingredientes incluidos, y se actualiza la mejor respuesta con
 *   |producto - suma|.
 *
 *   Se empieza en mask = 1 porque debe usarse al menos un ingrediente.
 *
 * Complejidad:
 *   O(2^n * n) en tiempo y O(n) en espacio.
 *   Es viable para n <= 10 o 15 aproximadamente, según los límites del juez.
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
#define MAX_N 2000
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAXN << 2
#define MOD  100999
#define MID (right+left)/2
#define OO 4000000000000000000

using namespace std;


signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int n, mask, sums, prods, answer= LONG_MAX;
    cin>>n;
    mask = 1<<n;
    vector<pii> ingredients(n);
    for(int i=0;i<n;i++){
        cin>>ingredients[i].first>>ingredients[i].second;
    }

    for(int i=1;i<mask;i++){
        sums = 0;
        prods = 1;
        for(int j=0;j<n;j++){
            if(i & (1<<j)){
                prods*= ingredients[j].first;
                sums+= ingredients[j].second;
            }
        }
        answer = min(answer , abs(prods-sums));
    }

    cout<<answer<<ENDL;
    return 0;
}