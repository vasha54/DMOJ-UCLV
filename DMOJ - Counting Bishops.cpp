/**
 * DMOJ - Counting Bishops
 * Temática: Programación Dinámica, Combinatoria, Diagonales
 *
 * Idea: Dos alfiles se atacan si comparten una diagonal. Las casillas del
 * tablero se dividen en dos colores; alfiles en colores distintos nunca se
 * atacan. Para cada color, las diagonales de una misma dirección se procesan
 * ordenadas por longitud ascendente. Al colocar alfiles en esas diagonales,
 * cada alfil ocupa una diagonal de la otra dirección, por lo que si ya hay
 * j-1 alfiles colocados, en la diagonal actual de longitud L quedan
 * L - (j-1) casillas disponibles.
 *
 * El DP para un color es:
 *   dp[i][j] = dp[i-1][j] + dp[i-1][j-1] * (L_i - (j-1))
 * donde i recorre las diagonales de ese color (de dos en dos en el arreglo
 * global) y L_i = squares(i).
 *
 * Finalmente se combinan ambos colores:
 *   ans = sum_{i=0}^{k} dp_color1[i] * dp_color2[k-i]
 *
 * Complejidad: O(n * k) con k <= 2n-2, es decir, O(n^2). Como n <= 500,
 * es muy eficiente.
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

int squares(int i) {
   if (i & 1) return i / 4 * 2 + 1;
   else return (i - 1) / 4 * 2 + 2;
}


int bishop_placements(int N, int K) {
    if (K > 2 * N - 1) return 0;

    vector<vector<int>> D(N * 2, vector<int>(K + 1, 0));

    for (int i = 0; i < N * 2; ++i) D[i][0] = 1;
    
    if (K >= 1) D[1][1] = 1;

    for (int i = 2; i < N * 2; ++i) {
        int len = squares(i);

        for (int j = 1; j <= K; ++j) {
            int val = D[i - 2][j];

            if (len >= j && D[i - 2][j - 1] != 0) {
                int ways = D[i - 2][j - 1] * (len - (j - 1)) % MOD;
                val = (val + ways) % MOD;
            }
            D[i][j] = val;
        }
    }

    int ans = 0;
    for (int i = 0; i <= K; ++i) {
        ans = (ans + D[N * 2 - 1][i] * D[N * 2 - 2][K - i]) % MOD;
    }

    return ans;
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE
    int n, k;
    cin>>n>>k;
    cout<<bishop_placements(n, k)<<ENDL;
    return 0;
}