/**
 * DMOJ - Descubriendo ADN
 * Temática: Programación Dinámica, XOR, Paridad
 *
 * Idea: Dada una cadena de caracteres 'A' y 'B', se desea transformarla en una
 * cadena de solo 'A' usando dos tipos de mutaciones:
 *   1. Cambiar un carácter individual (costo 1).
 *   2. Cambiar un prefijo completo de longitud K (costo 1).
 *
 * Representamos 'A' como 0 y 'B' como 1. Definimos P_i como la paridad de las
 * operaciones de prefijo que cubren la posición i. Entonces:
 *   - La operación de prefijo de longitud i se realiza si P_i != P_{i+1}
 *     (con P_{N+1} = 0).
 *   - El cambio individual en i se realiza si s_i != P_i.
 *
 * El costo total es:
 *   sum_{i=1}^N (P_i xor P_{i+1}) + sum_{i=1}^N (s_i xor P_i).
 *
 * Se resuelve con DP de izquierda a derecha. Sea dp[i][p] el costo mínimo
 * para las primeras i posiciones, terminando con P_i = p.
 *
 * Transición:
 *   dp[i+1][p'] = min_{p} ( dp[i][p] + (p xor p') + (s_{i+1} xor p') )
 *
 * Como solo hay dos estados, usamos dos variables dp0 y dp1.
 *
 * Inicialización (i=1):
 *   dp0 = s_1 (costo de cambio individual si P_1=0)
 *   dp1 = 1 - s_1 (costo de cambio individual si P_1=1)
 *
 * Al final, después de procesar N posiciones, debemos cerrar en P_{N+1}=0,
 * por lo que la respuesta es min(dp0, dp1 + 1).
 *
 * Complejidad: O(N) tiempo, O(1) espacio adicional.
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
    int N;
    string s;
    cin >> N >> s;

    int bit = (s[0] == 'B') ? 1 : 0;
    int dp0 = bit;        
    int dp1 = 1 - bit; 

    for (int i = 1; i < N; ++i) {
        bit = (s[i] == 'B') ? 1 : 0;
        int old0 = dp0, old1 = dp1;
        dp0 = min(old0, old1 + 1) + bit;
        dp1 = min(old0 + 1, old1) + (1 - bit);
    }

    int answer = min(dp0, dp1 + 1);
    cout << answer << ENDL;

    return 0;
}