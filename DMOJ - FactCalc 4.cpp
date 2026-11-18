/**
 * DMOJ - FactCalc 4
 * Temática: Aritmética, BigInteger manual
 *
 * Idea: El factorial de N se define como:
 *      N! = 1 * 2 * 3 * ... * N
 * con 0! = 1.
 *
 * Para N <= 50, 50! tiene 65 dígitos, por lo que no cabe en long long.
 * Como no se dispone de boost::multiprecision, se implementa la
 * multiplicación manualmente usando un vector de dígitos en base 10,
 * almacenados en orden inverso (unidades primero).
 *
 * Algoritmo:
 *   1. Inicializar digits = {1}.
 *   2. Para i = 2..N:
 *        - Multiplicar cada dígito por i y sumar el acarreo.
 *        - Propagar el acarreo añadiendo nuevos dígitos.
 *   3. Imprimir los dígitos en orden inverso (de más significativo a menos).
 *
 * Complejidad: O(N * D), donde D es la cantidad de dígitos del resultado
 * (a lo sumo 65 para N=50).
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

    int N;
    cin >> N;

    vector<int> digits;
    digits.push_back(1); // 0! = 1, 1! = 1

    for (int i = 2; i <= N; ++i) {
        int carry = 0;
        for (int j = 0; j < (int)digits.size(); ++j) {
            int prod = digits[j] * i + carry;
            digits[j] = prod % 10;
            carry = prod / 10;
        }
        while (carry > 0) {
            digits.push_back(carry % 10);
            carry /= 10;
        }
    }

    for (int i = (int)digits.size() - 1; i >= 0; --i) {
        cout << digits[i];
    }
    cout << ENDL;

    return 0;
}