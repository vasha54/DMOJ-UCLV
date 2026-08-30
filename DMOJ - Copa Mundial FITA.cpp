/**
 * DMOJ - Copa Mundial FITA
 * Temática: Combinatoria, Programación Dinámica (particiones etiquetadas)
 *
 * Idea: Se tienen N equipos distintos que deben dividirse en K grupos
 * etiquetados (cada grupo tiene una letra diferente). K divide a N, por lo
 * que cada grupo tendrá exactamente N/K equipos.
 *
 * El número de maneras de distribuir N objetos distintos en K grupos
 * etiquetados de igual tamaño (N/K) es:
 *   N! / ((N/K)!^K)
 * aunque como los grupos son etiquetados, no se divide por K!.
 *
 * Se reciben múltiples casos hasta EOF (<= 10^4). Como N, K <= 2000,
 * precalculamos factoriales e inversos modulares hasta 2000 y resolvemos
 * cada caso en O(1).
 *
 * Fórmula por caso:
 *   ans = fact[N] * pow(inv_fact[N/K], K) mod MOD
 *
 * Complejidad: O(MAX_N) precalculo, O(1) por consulta.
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
#define MAX_N 2005
#define MAX_PRIMES 2000010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2

using namespace std;

int fact[MAX_N], inv_fact[MAX_N];

int modpow(int a, int e) {
    int res = 1;
    while (e) {
        if (e & 1) res = res * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return res;
}

void precompute() {
    fact[0] = 1;
    for (int i = 1; i < MAX_N; i++)
        fact[i] = fact[i - 1] * i % MOD;

    inv_fact[MAX_N - 1] = modpow(fact[MAX_N - 1], MOD - 2);
    for (int i = MAX_N - 2; i >= 0; i--)
        inv_fact[i] = inv_fact[i + 1] * (i + 1) % MOD;
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE
    precompute();

    int N, K;
    while (cin >> N >> K) {
        int group_size = N / K;
        int ans = fact[N] * modpow(inv_fact[group_size], K) % MOD;
        cout << ans << ENDL;
    }

    return 0;
}