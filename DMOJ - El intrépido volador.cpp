/*
 * DMOJ - El intrépido volador
 * Temática: Greedy, BFS implícito por niveles
 *
 * Contexto: Se tiene una línea de N posiciones (0..N-1). En cada posición i
 * hay un entero a[i] que indica el máximo salto desde i: se puede elegir
 * cualquier d en [0, a[i]] y saltar a min(N-1, i+d). Se debe llegar de la
 * posición 0 a la posición N-1 con el mínimo número de saltos, o imprimir -1
 * si es imposible.
 *
 * Idea: Algoritmo clásico de "Jump Game II" (BFS implícito por niveles).
 * Se mantienen:
 *   - farthest: la posición más lejana alcanzable con los saltos explorados.
 *   - currentEnd: el final del nivel actual (posiciones alcanzables con
 *                 `jumps` saltos).
 *   - jumps: número de saltos dados.
 *
 * Se recorre i = 0..N-2:
 *   1. Si i > farthest, hay una posición inalcanzable: imprimir -1.
 *   2. Actualizar farthest = max(farthest, i + a[i]) (limitado a N-1).
 *   3. Si i == currentEnd, se terminó de explorar el nivel actual:
 *        - Si farthest == currentEnd, no se puede avanzar: imprimir -1.
 *        - En caso contrario, incrementar jumps y actualizar
 *          currentEnd = farthest.
 *        - Si currentEnd >= N-1, ya se llegó al final: terminar.
 *
 * Correctitud: Es un BFS implícito por niveles. Cada iteración extiende el
 * alcance usando un salto adicional solo cuando se agota el nivel actual, lo
 * cual garantiza el mínimo número de saltos.
 *
 * Complejidad: O(N) por caso de prueba, O(N) memoria para el arreglo.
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

    int cases;
    cin >> cases;

    while (cases--) {
        int n;
        cin >> n;

        vector<int> a(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }

        if (n == 1) {
            cout << 0 << ENDL;
            continue;
        }

        int farthest = 0;    
        int currentEnd = 0;  
        int jumps = 0;      
        bool impossible = false;

        for (int i = 0; i < n - 1; ++i) {
            if (i > farthest) {
                impossible = true;
                break;
            }

            farthest = max(farthest, min(n - 1, i + a[i]));

            if (i == currentEnd) {
                if (farthest == currentEnd) {
                    impossible = true;
                    break;
                }

                ++jumps;
                currentEnd = farthest;

                if (currentEnd >= n - 1) {
                    break;
                }
            }
        }

        if (impossible) {
            cout << -1 << ENDL;
        } else {
            cout << jumps << ENDL;
        }
    }

    return 0;
}