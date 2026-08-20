/**
 * DMOJ - Viaje vacuno
 * Temática: Programación Dinámica, Conteo de caminos
 *
 * Idea: Dado un pastizal rectangular de N x M con obstáculos ('*') y
 * espacio libre ('.'), contar el número de formas en que Bessie puede
 * viajar desde (R1, C1) hasta (R2, C2) en exactamente T segundos.
 * Cada segundo se mueve a una celda adyacente (N, S, E, O) y no puede
 * pisar obstáculos.
 *
 * Solución con DP:
 *  dp[t][i][j] = número de caminos que llegan a (i, j) en exactamente t
 *  segundos. Inicialmente dp[0][R1][C1] = 1 (suponiendo 0‑indexado o
 *  1‑indexado según convenga).
 *
 *  Para t = 0 .. T-1:
 *    Para cada celda (i,j) con dp[t][i][j] > 0 y no obstáculo:
 *        Para cada vecino (ni,nj) dentro de la cuadrícula y que sea '.':
 *            dp[t+1][ni][nj] += dp[t][i][j];
 *
 *  La respuesta es dp[T][R2][C2].
 *
 *  Complejidad: O(T * N * M). Suficiente para T <= 100, N,M <= 100.
 *  Si el tiempo es mayor, se puede optimizar la memoria usando dos capas
 *  (dp_actual y dp_siguiente).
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
#define MOD 1000000007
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

int dp[20][MAX_N][MAX_N]; 
char grid[MAX_N][MAX_N];
int N, M, T;
int R1, C1, R2, C2;

signed main()
{
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE

    cin >> N >> M >> T;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < M; ++j)
            cin >> grid[i][j];
    cin >> R1 >> C1 >> R2 >> C2;
    --R1; --C1; --R2; --C2;

    memset(dp, 0, sizeof(dp));
    dp[0][R1][C1] = 1;

    for (int t = 0; t < T; ++t) {
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < M; ++j) {
                if (dp[t][i][j] == 0 || grid[i][j] == '*') continue;
                for (int d = 0; d < 4; ++d) {
                    int ni = i + mov_r[d], nj = j + mov_c[d];
                    if (ni >= 0 && ni < N && nj >= 0 && nj < M && grid[ni][nj] == '.') {
                        dp[t+1][ni][nj] += dp[t][i][j];
                    }
                }
            }
        }
    }

    cout << dp[T][R2][C2] << ENDL;
    
    return 0; 
}