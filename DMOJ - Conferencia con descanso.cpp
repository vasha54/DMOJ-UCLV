/**
 * DMOJ - Conferencia con descanso
 * Temática: Aritmética, Conversión de tiempo
 *
 * Idea: Se conoce la hora de inicio y fin de una conferencia (horas y minutos)
 * y la duración del descanso N. Se debe encontrar el momento de inicio del
 * descanso de modo que la duración antes y después del descanso sea lo más
 * parecida posible, con la primera parte mayor o igual que la segunda.
 *
 * 1. Convertir todo a minutos desde las 00:00.
 *      inicio = A*60 + B
 *      fin    = C*60 + D
 *      total  = fin - inicio
 * 2. La suma de las duraciones antes y después del descanso es:
 *      S = total - N
 * 3. Queremos dividir S en dos partes X (antes) e Y (después) con X >= Y
 *    y X + Y = S, minimizando la diferencia X - Y.
 *      Si S es par, X = Y = S/2 (diferencia 0).
 *      Si S es impar, X = (S+1)/2, Y = (S-1)/2 (diferencia 1).
 * 4. El descanso comienza en: inicio + X.
 * 5. Convertir ese instante a horas y minutos y mostrarlo.
 *
 * Complejidad: O(1).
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
#define MAX_N 200010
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
    
    int A, B, C, D, N;
    cin >> A >> B >> C >> D >> N;

    int inicio = A * 60 + B;
    int fin = C * 60 + D;
    int total = fin - inicio;

    int S = total - N;
    int X = (S + 1) / 2; 

    int pausa = inicio + X;
    int hora = pausa / 60;
    int minuto = pausa % 60;

    cout << hora << ' ' << minuto << ENDL;
    
    return 0;
}