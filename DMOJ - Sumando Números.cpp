/**
 * DMOJ - Sumando Números
 * Temática: Programación Dinámica, Coin Changes
 *
 * Idea: Dado un número N, dos límites A y B, y un módulo M, se debe contar
 * de cuántas formas se puede representar N como suma de enteros positivos
 * donde cada sumando pertenece al intervalo [A, B]. Dos representaciones son
 * iguales si contienen los mismos sumandos sin importar el orden.
 *
 * Este es un problema clásico de conteo de combinaciones con una mochila
 * no acotada. Se define dp[x] = número de formas de obtener la suma x usando
 * los valores permitidos. Inicialmente dp[0] = 1 (una forma de sumar 0: no
 * usar ningún sumando).
 *
 * Para cada valor posible v desde A hasta B, se recorre x desde v hasta N
 * y se acumula:
 *      dp[x] = (dp[x] + dp[x - v]) % M
 * El bucle exterior sobre los valores y el interior creciente garantizan que
 * cada combinación se cuente exactamente una vez, sin importar el orden.
 *
 * La respuesta es dp[N] módulo M.
 *
 * Complejidad: O((B - A + 1) * N) en tiempo, O(N) en espacio.
 * Si N y B son grandes, podría ser lento, pero para los límites típicos del
 * problema es suficiente.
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
#define MAX_N 200005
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
    int N, A, B, M;
    cin>>N>>A>>B>>M;
    vector<int> ways(N+1,0);
    ways[0]=1;
    for(int coin=A;coin<=B;coin++){
        for(int j=coin;j<=N;j++){
            ways[j] = (ways[j] + ways[j-coin])%M; 
        }
    }
    cout<<ways[N]<<ENDL;
    return 0;
}