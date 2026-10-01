/**
 * DMOJ - Cercas para Pastos
 * Temática: Matematicas, Acarreos, DP de factibilidad, Greedy
 *
 * Idea: Dado x (cadena de digitos, sin ceros a la izquierda), hallar el menor
 * entero positivo y tal que y + reverse(y) = x. y no tiene ceros a la
 * izquierda; los ceros iniciales de reverse(y) se ignoran al leerlo como
 * entero. Si no existe, imprimir -1. Hay varios casos de prueba.
 * 
 * Paso 1. Longitud de y.
 *   Sea L la longitud de x y n la de y. Como reverse(y) < 10^n, la suma
 *   es menor que 2*10^n, asi que x tiene n o n+1 digitos. Por lo tanto
 *   n = L, o n = L-1 cuando x empieza en '1' (ese 1 es el acarreo final).
 *   A igual longitud, un y con menos digitos es menor, por eso se prueba
 *   primero n = L-1 y despues n = L.
 *
 * Paso 2. Columnas simetricas.
 *   Con y = d_0 d_1 ... d_{n-1} (d_0 el mas significativo), reverse(y)
 *   escrito con n digitos (con ceros a la izquierda si hace falta) tiene
 *   digitos d_{n-1} ... d_0. La columna i de la suma recibe
 *   d_i + d_{n-1-i}. Esa suma s es igual en las columnas j y k = n-1-j,
 *   y cumple 0 <= s <= 18.
 *
 * Paso 3. Recorrido de afuera hacia adentro.
 *   Sea a = los ultimos n digitos de x. Se procesan los pares (j, k) con
 *   j = 0, 1, ..., y un estado (ch, cl):
 *     ch = acarreo de salida que debe producir la columna alta j
 *          (inicio: 1 si n = L-1, 0 si n = L).
 *     cl = acarreo de entrada que llega a la columna baja k (inicio: 0).
 *   Para cada c' en {0,1} (acarreo de salida de la columna k):
 *     s     = a[k] + 10*c' - cl          debe estar en [0, 18]
 *     ch_in = a[j] + 10*ch - s           debe ser 0 o 1
 *     nuevo estado = (ch_in, c')
 *   Ademas se necesita un par de digitos con suma s y d_0 >= 1 si j = 0.
 *
 * Paso 4. Condicion final.
 *   n par:   tras h = n/2 pares, ch y cl son el mismo acarreo fisico:
 *            debe cumplirse ch == cl.
 *   n impar: la columna central m = h cumple 2*d_m + cl = a[m] + 10*ch,
 *            asi que v = a[m] + 10*ch - cl debe ser par, 0 <= v <= 18,
 *            y d_m = v/2 (con d_m >= 1 si n = 1).
 *
 * Paso 5. Minimalidad.
 *   Para un par con suma s, el digito minimo en la posicion j es
 *   d_j = max(lo, s-9), con lo = 1 si j = 0 y lo = 0 en otro caso; y
 *   d_k = s - d_j. Las dos opciones de c' dan sumas s que difieren en 10,
 *   y eso siempre da d_j distintos. Como y tiene longitud fija, minimizar
 *   el numero equivale a minimizar lexicograficamente, asi que basta
 *   elegir, de izquierda a derecha, la transicion con menor d_j entre las
 *   que aun pueden completarse. La factibilidad se precalcula con una
 *   tabla feas[j][ch][cl] de atras hacia adelante.
 *
 * Complejidad:
 * O(L) por caso de prueba (2 longitudes, h pasos, 4 estados, 2 opciones).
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

struct Tr { int d, s, chin, cp; };

static string solveLen(const string& x, int n, int top) {
    int L = x.size();
    vector<int> xs(n);
    for (int i = 0; i < n; i++) xs[i] = x[L - n + i] - '0';
    int h = n / 2;

    auto finalOk = [&](int ch, int cl) -> bool {
        if (n % 2 == 0) return ch == cl;
        int v = xs[h] + 10 * ch - cl;
        if (v < 0 || v % 2 || v / 2 > 9) return false;
        if (n == 1 && v / 2 < 1) return false;
        return true;
    };

    auto trans = [&](int j, int ch, int cl, Tr out[2]) -> int {
        int k = n - 1 - j, lo = (j == 0) ? 1 : 0, cnt = 0;
        for (int cp = 0; cp < 2; cp++) {
            int s = xs[k] + 10 * cp - cl;
            if (s < 0 || s > 18) continue;
            int chin = xs[j] + 10 * ch - s;
            if (chin != 0 && chin != 1) continue;
            int d = max(lo, s - 9);
            if (d > min(9LL, s)) continue;
            out[cnt++] = {d, s, chin, cp};
        }
        return cnt;
    };

    vector<array<array<char, 2>, 2>> feas(h + 1);
    for (int ch = 0; ch < 2; ch++)
        for (int cl = 0; cl < 2; cl++)
            feas[h][ch][cl] = finalOk(ch, cl);
    for (int j = h - 1; j >= 0; j--)
        for (int ch = 0; ch < 2; ch++)
            for (int cl = 0; cl < 2; cl++) {
                Tr t[2];
                int c = trans(j, ch, cl, t);
                char ok = 0;
                for (int i = 0; i < c; i++)
                    if (feas[j + 1][t[i].chin][t[i].cp]) ok = 1;
                feas[j][ch][cl] = ok;
            }

    int ch = top, cl = 0;
    if (!feas[0][ch][cl]) return "";
    string y(n, '0');
    for (int j = 0; j < h; j++) {
        Tr t[2];
        int c = trans(j, ch, cl, t);
        int best = -1;
        for (int i = 0; i < c; i++)
            if (feas[j + 1][t[i].chin][t[i].cp] &&
                (best == -1 || t[i].d < t[best].d))
                best = i;
        Tr b = t[best];
        y[j] = '0' + b.d;
        y[n - 1 - j] = '0' + (b.s - b.d);
        ch = b.chin;
        cl = b.cp;
    }
    if (n % 2 == 1) y[h] = '0' + (xs[h] + 10 * ch - cl) / 2;
    return y;
}

signed main() {
    //OPTIMIZAR_IO
    //PRESICION(0)
    //READ_FILE
    //WRITE_FILE
    int cases;
    string x;
    cin >> cases;
    while (cases--) {
        cin >> x;
        int L = x.size();
        string ans;
        if (L >= 2 && x[0] == '1') ans = solveLen(x, L - 1, 1);
        if (ans.empty()) ans = solveLen(x, L, 0);
        cout << (ans.empty() ? "-1" : ans) << ENDL;
    }

    return 0;
}