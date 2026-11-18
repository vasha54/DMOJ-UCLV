/**
 * DMOJ - Es la hora del montaje
 * Temática: Simulación, Comparación lexicográfica
 *
 * Idea:
 *   Los héroes y villanos forman una cadena de N parejas rivales ordenadas
 *   por importancia. La pareja 1 es la más importante (héroe principal vs
 *   villano principal), la 2 son sus compinches, y así sucesivamente.
 *
 *   Si el héroe de la pareja i tiene poder H[i] y el villano V[i], tras D
 *   días de entrenamiento el héroe tiene H[i]+D. El ganador de la pareja i:
 *     - es el héroe si H[i]+D > V[i],
 *     - es el villano si H[i]+D < V[i],
 *     - si H[i]+D == V[i], se decide por la pareja i+1 (o gana el héroe si
 *       es la última pareja).
 *
 *   Por tanto, el resultado global es una comparación lexicográfica entre las
 *   secuencias (H[1]+D, H[2]+D, ...) y (V[1], V[2], ...). Gana el héroe si en
 *   la primera posición donde difieren, H[i]+D > V[i]; si nunca difieren,
 *   gana el héroe por la regla del empate final.
 *
 *   Sea d[i] = V[i] - H[i]. Necesitamos el mínimo D >= 0 tal que, en la
 *   primera posición i con d[i] != D, se cumpla D > d[i] (o todas las d[i]
 *   sean iguales a D, en cuyo caso gana el héroe).
 *
 *   - Si d[1] < 0, el héroe ya gana en la primera pareja: D = 0.
 *   - Si d[1] >= 0, probamos D = d[1]. Buscamos la primera i con d[i] != d[1].
 *       * Si no existe, D = d[1] funciona (empate total -> héroe).
 *       * Si existe y d[1] > d[i], D = d[1] funciona.
 *       * En caso contrario, D = d[1] falla; el mínimo que funciona es
 *         D = d[1] + 1 (en la primera pareja el héroe ya supera al villano).
 *
 * Complejidad: O(N) en tiempo y O(N) en espacio.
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


signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int N;
    cin >> N;

    vector<int> H(N), V(N);
    for (int i = 0; i < N; ++i) cin >> H[i];
    for (int i = 0; i < N; ++i) cin >> V[i];

    int d1 = V[0] - H[0];

    if (d1 < 0) {
        cout << 0 << ENDL;
        return 0;
    }

    int answer = d1;

    for (int i = 1; i < N; ++i) {
        int di = V[i] - H[i];
        if (di != d1) {
            if (d1 < di) {
                answer = d1 + 1;
            }
            break;
        }
    }

    cout << answer << ENDL;
    return 0;


    return 0;
}