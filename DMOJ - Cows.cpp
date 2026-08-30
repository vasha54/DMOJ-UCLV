/**
 * DMOJ - Cows
 * Temática: Programación Dinámica, Conteo de secuencias con restricciones
 *
 * Idea: Dados U mayúsculas y L minúsculas, y un conjunto P de pares
 * ordenados de letras adyacentes válidos (cada letra puede ser mayúscula o
 * minúscula), contar el número de palabras válidas que usan exactamente U
 * mayúsculas y L minúsculas, módulo 97654321.
 *
 * Se utiliza DP de estados:
 *   dp[u][l][c] = número de palabras con u mayúsculas, l minúsculas y que
 *                 terminan en la letra c.
 *
 * Inicialización:
 *   Para cada letra c mayúscula: dp[1][0][c] = 1
 *   Para cada letra c minúscula: dp[0][1][c] = 1
 *
 * Transición:
 *   Para cada estado (u, l, c) y para cada par válido (c -> d):
 *     - Si d es mayúscula y u+1 <= U: dp[u+1][l][d] += dp[u][l][c]
 *     - Si d es minúscula y l+1 <= L: dp[u][l+1][d] += dp[u][l][c]
 *
 * La respuesta es la suma de dp[U][L][c] sobre todas las letras c.
 *
 * Complejidad: O(52^2 * U * L) ≈ 170 millones en el peor caso, aceptable
 * para U,L ≤ 250. Memoria: O(52 * (U+1) * (L+1)) ≈ 13 MB.
 */

#include <bits/stdc++.h>
#include <bitset>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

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
#define REP(x) for(int i=1;i<=x;i++)
#define int long long
#define uint unsigned long long
#define PRINT_LINE cout<<ENDL;
#define MAX_N 110
#define SHIT 500
#define MAXTREE  (MAX_N << 2)
#define MOD 97654321
#define MAXLETTERS 52 // 26 mayúsculas + 26 minúsculas
#define OFFSET 200
#define INF 1e18
#define INF_NEG -1e18
#define pii pair<int,int>
#define tiib tuple<int,int,bool>
#define tiii tuple<int,int,int>
#define midle (left+right)/2   

using namespace std;
using namespace __gnu_pbds;


int mov_r[] = { 0, 0, 1,-1};
int mov_c[] = { 1,-1, 0, 0};

int U, L, P;
vector<int> adj[MAXLETTERS]; 
int dp[251][251][MAXLETTERS]; 

int charToIdx(char c) {
    if ('A' <= c && c <= 'Z') return c - 'A';
    else return 26 + (c - 'a');
}

char idxToChar(int idx) {
    if (idx < 26) return 'A' + idx;
    else return 'a' + (idx - 26);
}

bool isUpper(int idx) {
    return idx < 26;
}


signed main()
{
    PRESICION(2)
    READ_FILE
    //WRITE_FILE

    cin >> U >> L >> P;
    for (int i = 0; i < P; i++) {
        char a, b;
        cin >> a >> b;
        int ia = charToIdx(a);
        int ib = charToIdx(b);
        adj[ia].push_back(ib);
    }

    memset(dp, 0, sizeof(dp));

    for (int c = 0; c < MAXLETTERS; c++) {
        if (isUpper(c)) {
            if (U >= 1) dp[1][0][c] = 1;
        } else {
            if (L >= 1) dp[0][1][c] = 1;
        }
    }

    for (int u = 0; u <= U; u++) {
        for (int l = 0; l <= L; l++) {
            for (int c = 0; c < MAXLETTERS; c++) {
                if (dp[u][l][c] == 0) continue;
                for (int d : adj[c]) {
                    if (isUpper(d)) {
                        if (u + 1 <= U) {
                            dp[u+1][l][d] = (dp[u+1][l][d] + dp[u][l][c]) % MOD;
                        }
                    } else {
                        if (l + 1 <= L) {
                            dp[u][l+1][d] = (dp[u][l+1][d] + dp[u][l][c]) % MOD;
                        }
                    }
                }
            }
        }
    }

    int ans = 0;
    for (int c = 0; c < MAXLETTERS; c++) {
        ans = (ans + dp[U][L][c]) % MOD;
    }
    cout << ans << ENDL;
    
    return 0; 
}