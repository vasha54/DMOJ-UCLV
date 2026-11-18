/**
 * DMOJ - Conexion
 * Temática: Teoría de números, Máximo común divisor (GCD)
 *
 * Idea:
 *   Se tienen n trozos de longitudes a_1, a_2, ..., a_n. Se desea cortarlos
 *   todos en segmentos de la misma longitud L, aprovechando todo el material.
 *   Por tanto, L debe dividir exactamente a cada a_i:
 *
 *          L | a_i   para todo i.
 *
 *   El mayor L posible es el máximo común divisor de todos los trozos:
 *
 *          L = gcd(a_1, a_2, ..., a_n).
 *
 *   - Si p = 0, Alfredo pregunta por la longitud de cada trozo: respuesta L.
 *
 *   - Si p = 1, Valido pregunta por la mínima cantidad de cortes.
 *     Un trozo de longitud a_i se divide en a_i / L segmentos, lo que requiere
 *     (a_i / L) - 1 cortes. Sumando sobre todos los trozos:
 *
 *          cortes = sum_i (a_i / L - 1)
 *                 = (sum_i a_i) / L - n.
 *
 * Complejidad:
 *   - Calcular el gcd: O(n log(max a_i)).
 *   - Sumar longitudes: O(n).
 *   - Memoria adicional: O(1).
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

    int n, p, a;
    cin >> n >> p;

    int g = 0;
    int sum = 0;

    for (int i = 0; i < n; ++i) {
        cin >> a;
        g = std::gcd(g, a);
        sum += a;
    }

    if (p == 0) {
        cout << g << ENDL;
    } else {
        int cuts = sum / g - n;
        cout << cuts << ENDL;
    }

    return 0;
}