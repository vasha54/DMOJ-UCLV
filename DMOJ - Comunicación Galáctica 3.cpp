/**
 * DMOJ - Comunicación Galáctica 3
 * Temática: Teoría de números, GCD, Fibonacci, Fast Doubling
 *
 * Idea:
 *   Se pide calcular gcd(F(m), F(n)) módulo 1 000 000 007, donde F es la
 *   sucesión de Fibonacci con F(0)=0 y F(1)=1.
 *
 *   Identidad clave:
 *       gcd(F(m), F(n)) = F(gcd(m, n)).
 *
 *   Por tanto, basta con calcular g = gcd(m, n) y luego obtener F(g) módulo
 *   MOD. Como m, n pueden ser hasta 10^18, no se puede iterar hasta g. Se usa
 *   la técnica de Fast Doubling, que calcula F(n) en O(log n):
 *
 *       F(2k)   = F(k) * (2F(k+1) - F(k))
 *       F(2k+1) = F(k+1)^2 + F(k)^2
 *
 *   La función fibonacci(n) devuelve el par {F(n), F(n+1)} módulo MOD.
 *
 * Complejidad:
 *   - Por consulta: O(log(max(m,n))) por el gcd y O(log g) por Fast Doubling.
 *   - Total: O(Q log(max(m,n))), adecuado para Q <= 1e5.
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


pair<int, int> fibonacci(int n) {
    if (n == 0) return {0, 1};

    pair<int, int> p = fibonacci(n >> 1);
    int a = p.first;   
    int b = p.second;  

    int c = a * ((2 * b % MOD - a + MOD) % MOD) % MOD;

    int d = (a * a % MOD + b * b % MOD) % MOD;

    if (n & 1LL) {
        return {d, (c + d) % MOD};
    } else {
        return {c, d};
    }
}



signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    int Q;
    cin >> Q;

    while (Q--) {
        int m, n;
        cin >> m >> n;

        int g = std::gcd(m, n);
        int fg = fibonacci(g).first;

        cout << fg << '\n';
    }


    return 0;
}