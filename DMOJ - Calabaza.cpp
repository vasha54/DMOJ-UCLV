/**
 * DMOJ - Calabaza
 * Temática: Álgebra sobre GF(2), Transformada de Möbius sobre subconjuntos
 *
 * Idea: Un toque en la calabaza i envía una chispa que se propaga i pasos. Por el
 * triángulo de Pascal sobre GF(2), la calabaza j cambia de estado si y solo
 * si C(i, j) es impar. Por el teorema de Lucas:
 *
 *      C(i, j) es impar  <=>  j es un submask de i  (j & i == j).
 *
 * Por tanto, si elegimos un subconjunto S de toques (cada toque se usa a lo
 * sumo una vez, pues dos veces se cancelan), el cambio de estado en j es:
 *
 *      toggle(j) = XOR_{i en S, j submask de i} 1
 *
 * y queremos toggle(j) = 1 si la vela j está apagada, o 0 si ya está
 * encendida. Sea d[j] = 1 - vela[j] (deseo de cambio). Entonces:
 *
 *      d[j] = XOR_{i >= j, j submask de i} s[i]
 *
 * donde s[i] = 1 si tocamos la calabaza i. Esta es una transformada zeta de
 * supersets sobre GF(2). Sobre GF(2) esta transformada es su propia inversa,
 * por lo que:
 *
 *      s[i] = XOR_{j superset i} d[j]
 *
 * Calculamos s con la transformada de supersets en O(M log M), con M la
 * menor potencia de 2 mayor o igual que N. Luego contamos cuántos s[i] = 1
 * para i en [0, N-1].
 *
 * Complejidad: O(N log N) en tiempo y O(N) en memoria.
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
    cin >> N;

    string s;
    cin >> s;

    int M = 1;
    while (M < N) M <<= 1;

    vector<int> a(M, 0);
    for (int j = 0; j < N; ++j) {
        a[j] = (s[j] == '0') ? 1 : 0;
    }

    for (int bit = 0; (1 << bit) < M; ++bit) {
        for (int mask = 0; mask < M; ++mask) {
            if ((mask & (1 << bit)) == 0) {
                a[mask] ^= a[mask | (1 << bit)];
            }
        }
    }

    int ans = 0;
    for (int i = 0; i < N; ++i) {
        ans += a[i];
    }

    cout << ans << ENDL;

    return 0;
}