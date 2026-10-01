/**
 * DMOJ - Cadena binaria
 * Temática: Búsqueda, Interacción, Estrategia adaptativa
 *
 * Idea: Hay una cadena binaria oculta s de longitud n (par, 2 <= n <= 1000).
 * Se consulta "? q" y se responde segun m = cantidad de posiciones donde
 * s_i = q_i:
 *   2 si m = n (q es igual a s)
 *   1 si m = n/2
 *   0 en cualquier otro caso
 * Limite: 1432 consultas. El interactor no es adaptativo.
 * (El enunciado dice {1,2,3}, pero las respuestas reales son {0,1,2}.)
 *
 * Por que falla la idea "un solo 1 en la posicion i":
 * Si k es la cantidad de unos de s, esa consulta tiene m = n-k-1 (si s_i = 0)
 * o m = n-k+1 (si s_i = 1). Solo responde 1 cuando k = n/2 +- 1. Para
 * cualquier otro k todas las respuestas son 0 y no se aprende nada.
 *
 * Paso 1. Buscar q0 con respuesta 1.
 *   Si q es uniforme, m ~ Binomial(n, 1/2) sin importar s, asi que
 *   p = C(n, n/2) / 2^n ~ sqrt(2 / (pi n)). Para n = 1000, p ~ 0.0252.
 *   Con T = 1432 - n - 1 = 431 intentos, la probabilidad de no encontrar
 *   ninguno es (1-p)^T ~ e^(-10.9) ~ 1.8e-5. Si alguna respuesta es 2, se
 *   termina de inmediato.
 *
 * Paso 2. Vector de errores.
 *   e_i = q0_i xor s_i (e_i = 1 significa que q0 falla en la posicion i).
 *   Como m(q0) = n/2, e tiene exactamente n/2 unos y s = q0 xor e.
 *
 * Paso 3. Comparar errores por pares.
 *   Se invierten los bits 0 e i de q0. Invertir el bit j cambia m en +1 si
 *   e_j = 1 (deja de fallar) y en -1 si e_j = 0 (empieza a fallar). Entonces:
 *     e_0 != e_i  =>  cambio total 0       =>  m = n/2      =>  r = 1
 *     e_0 == e_i  =>  cambio total +-2     =>  m = n/2 +- 2 =>  r = 0
 *   (r = 2 solo si n = 4 y m = n; en ese caso la consulta ya es s.)
 *   Con n-1 consultas se obtiene f_i = e_0 xor e_i para todo i.
 *
 * Paso 4. Desempate.
 *   Se conoce e salvo complemento (e = f xor e_0), y ambas opciones tienen
 *   n/2 unos, asi que no se distinguen por conteo. Sea cand = q0 xor f:
 *     si e_0 = 0, cand = s
 *     si e_0 = 1, cand = complemento de s
 *   Una consulta a cand decide: si r = 2 es s; si no, s es su complemento.
 *
 * Complejidad:
 * Consultas: T + (n-1) + 1 = 1431 <= 1432. Tiempo: O(n^2) total.
 * Sirve para cualquier s (ordenada o no) y cualquier n par, incluido n = 2.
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

int query(const string& q) {
    cout << "? " << q << endl;
    int r;
    cin >> r;
    return r;
}

void answer(const string& s) {
    cout << "! " << s << endl;
    exit(0);
}

char flip(char c) { return c == '0' ? '1' : '0'; }

signed main() {
    //OPTIMIZAR_IO
    //PRESICION(0)
    //READ_FILE
    //WRITE_FILE
    
    int n;
    cin >> n;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

    const int LIMIT = 1432;
    int attempts = LIMIT - n - 1;

    string q0(n, '0');
    bool found = false;
    for (int t = 0; t < attempts; t++) {
        for (int i = 0; i < n; i++) q0[i] = '0' + (rng() & 1);
        int r = query(q0);
        if (r == 2) answer(q0);
        if (r == 1) { found = true; break; }
    }
    if (!found) answer(string(n, '0'));

    vector<int> f(n, 0);
    for (int i = 1; i < n; i++) {
        string q = q0;
        q[0] = flip(q[0]);
        q[i] = flip(q[i]);
        int r = query(q);
        if (r == 2) answer(q);
        f[i] = (r == 1) ? 1 : 0;
    }

    string cand(n, '0');
    for (int i = 0; i < n; i++) cand[i] = f[i] ? flip(q0[i]) : q0[i];
    if (query(cand) == 2) answer(cand);

    string comp(n, '0');
    for (int i = 0; i < n; i++) comp[i] = flip(cand[i]);
    answer(comp);

    return 0;
}