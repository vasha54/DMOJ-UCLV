/**
 * DMOJ - Cambio de Monedas
 * Temática: Programación Dinámica, Coin Change (combinaciones)
 *
 * Idea: Se tienen 5 tipos de monedas: 1, 5, 10, 25 y 50 centavos.
 * Dado un monto N (hasta 7489), contar el número de formas de dar cambio
 * usando combinaciones ilimitadas de estas monedas, sin importar el orden
 * de las monedas.
 *
 * DP clásico de coin change:
 *   dp[x] = número de combinaciones para formar x.
 *   Inicialmente dp[0] = 1.
 *   Para cada moneda c (en cualquier orden, idealmente creciente):
 *       para x desde c hasta MAX_N:
 *           dp[x] += dp[x - c]
 *
 * El bucle exterior sobre monedas y el interior creciente garantizan que
 * cada combinación se cuente exactamente una vez (combinaciones, no
 * permutaciones).
 *
 * Como la entrada contiene múltiples casos (EOF), se precalcula dp una vez
 * y se responden las consultas en O(1).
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
#define MAX_N 7500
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

    int ways[MAX_N];
    fill(ways,ways+MAX_N,0);
    ways[0] = 1;
    int coins[] ={1,5,10,25,50};

    for (int j=0;j<5;j++)
    {
        for (int i=coins[j];i<MAX_N;i++)
        {
            ways[i] += ways[i-coins[j]];
        }
    }


    int n ;
    while (cin>>n)
    {
        cout<<ways[n]<<ENDL;
    }

    return 0;
}