/**
 * DMOJ - Cerradura
 * Temática: Teoría de números, Criba de primos, Búsqueda binaria, Fórmula de Legendre
 *
 * Idea:
 *   La caja muestra el producto 1·2·…·n = n! tras n giros y se abre cuando
 *   n! es múltiplo de m. Como n = 0 no cuenta (mínimo un giro), se busca el
 *   mínimo n >= 1 tal que:
 *
 *          m | n!
 *
 *   Factorizamos m:
 *
 *          m = p1^e1 · p2^e2 · … · pk^ek.
 *
 *   Por el teorema fundamental de la aritmética, m | n! si y solo si para
 *   cada primo pi:
 *
 *          v_{pi}(n!) >= ei,
 *
 *   donde v_p(n!) es el exponente de p en la factorización de n!. Por la
 *   fórmula de Legendre:
 *
 *          v_p(n!) = ⌊n/p⌋ + ⌊n/p²⌋ + ⌊n/p³⌋ + …
 *
 *   Para cada factor primo p^e de m, se busca por búsqueda binaria el mínimo
 *   n tal que v_p(n!) >= e. La respuesta es el máximo de esos mínimos (pues
 *   n debe satisfacer simultáneamente todas las restricciones).
 *
 *   Como m <= 10^12, alcanza con cribar los primos hasta 10^6 (raíz de 10^12).
 *   Si tras dividir por todos esos primos queda un número q > 1, entonces q
 *   es primo (con exponente 1) y su requisito es n >= q.
 *
 *   Caso m = 1: cualquier n! es múltiplo de 1, y como mínimo se hace 1 giro,
 *   la respuesta es 1.
 *
 * Complejidad:
 *   - Criba: O(LIM log log LIM), con LIM = 10^6.
 *   - Cada caso: se recorren los primos hasta √temp y se hace búsqueda
 *     binaria por cada factor primo. En la práctica, muy rápido para
 *     T <= 100 y m <= 10^12.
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
#define MAX_N 1000000
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAXN << 2
#define MOD  1000000007
#define MID (right+left)/2
#define OO 4000000000000000000

using namespace std;


vector<int> primes;

void sieve() {
    vector<bool> is_prime(MAX_N + 1, true);
    is_prime[0] = is_prime[1] = false;

    for (int i = 2; i <= MAX_N; ++i) {
        if (is_prime[i]) {
            primes.push_back(i);
            if (1LL * i * i <= MAX_N) {
                for (int j = 1LL * i * i; j <= MAX_N; j += i) {
                    is_prime[j] = false;
                }
            }
        }
    }
}

int vp(int n, int p) {
    int res = 0;
    while (n > 0) {
        n /= p;
        res += n;
    }
    return res;
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    sieve();

    int T;
    cin >> T;

    while (T--) {
        int m;
        cin >> m;

        if (m == 1) {
            cout << 1 << ENDL;
            continue;
        }

        int temp = m;
        int ans = 0;

        for (int p : primes) {
            if (1LL * p * p > temp) break;
            if (temp % p != 0) continue;

            int e = 0;
            while (temp % p == 0) {
                temp /= p;
                ++e;
            }

            int lo = 1;
            int hi = 1LL * p * e; 

            while (lo < hi) {
                int mid = lo + (hi - lo) / 2;
                if (vp(mid, p) >= e) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }

            ans = max(ans, lo);
        }

        if (temp > 1) {
            ans = max(ans, temp);
        }

        cout << ans << ENDL;
    }

    return 0;
}