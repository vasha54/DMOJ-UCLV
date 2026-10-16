/**
 * DMOJ - Comprando Caramelos
 * Temática: Programación Dinámica, Mochila acotada 
 *
 * John tiene P unidades de dinero y N tipos de dulces. Para cada tipo i
 * se conoce la cantidad disponible A[i] (a lo sumo 3 unidades) y el precio
 * Ps[i]. Se desea contar de cuántas formas distintas puede gastar exactamente
 * todo el dinero.
 *
 * Se usa DP con un arreglo dp[x] = número de formas de gastar exactamente x.
 * Inicialmente dp[0] = 1 y el resto 0.
 *
 * Para cada tipo de dulce i, se recorre j desde P hasta Ps[i] en orden
 * descendente. En cada j se suma la contribución de comprar 1, 2 o 3 unidades
 * del tipo i (siempre que A[i] lo permita):
 *
 *      dp[j] += dp[j - Ps[i]]                    (si A[i] >= 1)
 *      dp[j] += dp[j - 2*Ps[i]]                  (si A[i] >= 2)
 *      dp[j] += dp[j - 3*Ps[i]]                  (si A[i] >= 3)
 *
 * El recorrido descendente garantiza que dp[j - k*Ps[i]] siempre se refiere
 * al estado ANTES de procesar el tipo i, evitando contar la misma combinación
 * más de una vez. Esto implementa correctamente una mochila acotada donde cada
 * tipo puede usarse hasta 3 veces.
 *
 * Complejidad: O(N * P) en tiempo, O(P) en espacio. Con N, P <= 2*10^5,
 * es eficiente.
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
#define MAX_N 200010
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
    
    int N,P;
    cin>>N>>P;
    vector<int> A(N), Ps(N);
    
    for(int i=0;i<N;i++) cin>>A[i];
    for(int i=0;i<N;i++) cin>>Ps[i];

    vector<int> dp(P+2,0);

    dp[0] = 1;

    for(int i=0;i<N;i++){
        for(int j=P; j>=Ps[i]; j--){
            dp[j] += dp[j-Ps[i]];
            if( j - (Ps[i]* 2) >= 0 && A[i]>=2){
                dp[j] += dp[j-Ps[i]*2];
            }
            if( j - (Ps[i]* 3) >= 0 && A[i]>=3){
                dp[j] += dp[j-Ps[i]*3];
            }
        }
    }

    cout<<dp[P]<<ENDL;
    
    return 0;
}