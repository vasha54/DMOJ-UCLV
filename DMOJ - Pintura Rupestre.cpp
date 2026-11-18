/**
 * DMOJ - Pintura Rupestre
 * Temática: Teoría de números, Mínimo común múltiplo (LCM)
 *
 * Idea: Se debe verificar si los restos n mod i para i = 1..k son todos
 * distintos.
 *
 * Observación clave: Como n mod i < i, si todos los restos son distintos,
 * entonces los primeros i restos deben ser exactamente {0, 1, ..., i-1}.
 * En particular, para cada i <= k se debe cumplir:
 *      n mod i = i - 1
 * que equivale a:
 *      n + 1 ≡ 0 (mod i)
 * Es decir, cada i desde 1 hasta k debe dividir a n + 1. Esto ocurre si y
 * solo si:
 *      lcm(1, 2, ..., k) | (n + 1)
 *
 * Por tanto, basta con calcular el LCM de 1..k y comprobar si divide a n+1.
 * Como el LCM crece muy rápido, se detiene el cálculo en cuanto supere n+1
 * (en ese caso la respuesta es NO). Se usa __int128 para evitar desbordamiento
 * al multiplicar.
 *
 * Caso especial: si k = 1, solo hay un resto (n mod 1 = 0), que es trivialmente
 * distinto, por lo que la respuesta es YES.
 *
 * Complejidad: O(min(k, log(n))) por caso, ya que el LCM supera n+1 en muy
 * pocas iteraciones. Espacio O(1).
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
#define MAX_N 1010
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2
#define OO 4000000000000000000

using namespace std;

int gcdll(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

bool restosDistintos(int n, int k) {
    if (k == 1) return true;

    int target = n + 1;
    int lcm = 1;

    for (int i = 2; i <= k; ++i) {
        int g = gcdll(lcm, i);
        __int128 next = (__int128)(lcm / g) * i;
        if (next > target) return false;
        lcm = (int)next;
    }

    return (target % lcm == 0);
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int T;
    cin >> T;

    while (T--) {
        long long n, k;
        cin >> n >> k;

        cout << (restosDistintos(n, k) ? "YES" : "NO") << '\n';
    }
    
    return 0;
}