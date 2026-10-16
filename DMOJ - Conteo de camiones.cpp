/**
 * DMOJ - Conteo de camiones
 * Temática: Matemáticas, Sistemas de numeración, Base 9
 *
 * Idea: Se deben rotular N camiones con los N enteros positivos más pequeños
 * que NO contienen el dígito D. Se pide el mayor de ellos, es decir, el
 * N-ésimo número positivo que evita el dígito D.
 *
 * Como se prohíbe un dígito, quedan 9 dígitos permitidos. El problema se
 * reduce a contar en base 9, pero con la restricción de que el primer dígito
 * no puede ser 0.
 *
 * Sean A los 9 dígitos permitidos ordenados ascendentemente, y A_nonzero
 * los dígitos permitidos distintos de 0.
 *
 * Cantidad de números de longitud exactamente L:
 *   - L = 1: |A_nonzero|
 *   - L >= 2: |A_nonzero| * 9^(L-1)
 *
 * Sumando estas cantidades se encuentra la longitud L del N-ésimo número.
 * Sea N' = N - suma_anteriores la posición (1-indexada) dentro de los números
 * de longitud L.
 *
 * El primer dígito se obtiene como:
 *   first = A_nonzero[(N'-1) / 9^(L-1)]
 *
 * Los L-1 dígitos restantes se obtienen convirtiendo (N'-1) % 9^(L-1) a base 9
 * y mapeando cada dígito de base 9 al dígito correspondiente en A.
 *
 * Complejidad: O(L) donde L es la cantidad de dígitos del resultado (≤ 19).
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



signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE
    int N;
    int D;
    cin >> N >> D;

    vector<int> A;
    for (int i = 0; i <= 9; ++i) {
        if (i != D) A.push_back(i);
    }

    vector<int> A_nonzero;
    for (int x : A) {
        if (x != 0) A_nonzero.push_back(x);
    }

    vector<int> pow9(20);
    pow9[0] = 1;
    for (int i = 1; i < 20; ++i) {
        pow9[i] = pow9[i - 1] * 9;
    }

    int L = 1;
    int sum = 0;
    int countL = 0;
    while (true) {
        if (L == 1) {
            countL = A_nonzero.size();
        } else {
            countL = (int)A_nonzero.size() * pow9[L - 1];
        }
        if (sum + countL >= N) {
            break;
        }
        sum += countL;
        ++L;
    }

    int Nprime = N - sum;  

    string result;
    int first_index = (Nprime - 1) / pow9[L - 1];
    int rest = (Nprime - 1) % pow9[L - 1];
    result += to_string(A_nonzero[first_index]);

    string rest_str;
    for (int i = 0; i < L - 1; ++i) {
        rest_str += char('0' + A[rest % 9]);
        rest /= 9;
    }
    reverse(rest_str.begin(), rest_str.end());
    result += rest_str;

    cout << result << ENDL;

    return 0;
}