/**
 * DMOJ - Reunión en la fuente
 * Temática: Teoría de números, MCD, MCM, Paridad
 *
 * Idea:
 *   Daniela tarda a minutos en ir de su casa a la fuente. Si no encuentra a
 *   Galina, regresa a su casa y vuelve a la fuente, repitiendo el ciclo.
 *
 *   Por tanto, Daniela está en la fuente en los instantes:
 *
 *          a, 3a, 5a, 7a, ...
 *
 *   es decir, en los múltiplos IMPARES de a.
 *
 *   De igual forma, si Galina tarda b minutos, está en la fuente en:
 *
 *          b, 3b, 5b, 7b, ...
 *
 *   Para que se encuentren, debe existir un instante que sea múltiplo impar
 *   de a y también múltiplo impar de b:
 *
 *          (2k + 1) * a = (2m + 1) * b.
 *
 *   Sea g = gcd(a, b), y escribamos:
 *
 *          a = g * x,      b = g * y,      gcd(x, y) = 1.
 *
 *   La condición anterior se convierte en:
 *
 *          (2k + 1) * x = (2m + 1) * y.
 *
 *   Como x e y son coprimos, y divide a (2k+1). Para que ambos lados puedan
 *   ser iguales usando solo múltiplos impares, es necesario y suficiente que
 *   x e y sean IMPARES. Si alguno de ellos es par, nunca coincidirán en la
 *   fuente.
 *
 *   Si ambos son impares, el menor instante de encuentro es el mínimo común
 *   múltiplo:
 *
 *          lcm(a, b) = (a / g) * b.
 *
 *   Por tanto:
 *      - Si x e y son impares: respuesta = lcm(a, b).
 *      - En caso contrario: respuesta = -1.
 *
 * Complejidad: O(log(min(a, b))) por el cálculo del gcd.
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
#define LOG 64

using namespace std;



signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int a, b, g, x, y, answer =-1;
    cin>>a>>b;
    g = std::gcd(a,b);
    
    x = a / g;
    y = b / g;
    if (x % 2 == 1 && y % 2 == 1) answer = (a / g) * b;
    cout<< answer<<ENDL;

    return 0;
}
