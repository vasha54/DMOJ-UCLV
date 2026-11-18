/**
 * DMOJ - Conversión Hexadecimal 
 * Temática: Sistemas de numeración, Cadenas, Manipulación de bits
 *
 * Idea: Un dígito hexadecimal equivale a 4 bits, y un dígito octal equivale a
 * 3 bits. Para convertir sin pasar por decimal (lo que permite números muy
 * grandes), se expande cada dígito hexadecimal a su representación binaria de
 * 4 bits, se agrupa el binario en bloques de 3 bits comenzando por la derecha
 * y se convierte cada bloque a su dígito octal.
 *
 * Pasos:
 *   1. Convertir cada carácter hexadecimal a su valor (0..15).
 *   2. Escribir cada valor en binario con exactamente 4 bits.
 *   3. Rellenar con ceros a la izquierda hasta que la longitud sea múltiplo
 *      de 3.
 *   4. Agrupar de izquierda a derecha en bloques de 3 bits y convertir cada
 *      bloque a octal.
 *   5. Eliminar ceros a la izquierda del resultado (dejando al menos un 0 si
 *      el número original era 0).
 *
 * Complejidad: O(n), donde n es la cantidad de dígitos hexadecimales.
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

int hexValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

string toBinary4(int v) {
    string bits = "";
    for (int i = 3; i >= 0; --i) {
        bits.push_back(((v >> i) & 1) ? '1' : '0');
    }
    return bits;
}

string binaryToOctal(const string& bin) {
    string oct = "";
    for (int i = 0; i < (int)bin.size(); i += 3) {
        int v = 0;
        for (int j = 0; j < 3; ++j) {
            v = v * 2 + (bin[i + j] - '0');
        }
        oct.push_back(char('0' + v));
    }
    return oct;
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    string hex;
    cin >> hex;

    string bin = "";
    for (char c : hex) {
        int v = hexValue(c);
        bin += toBinary4(v);
    }

    while (bin.size() % 3 != 0) bin = "0" + bin;
    

    string oct = binaryToOctal(bin);

    int pos = 0;
    while (pos + 1 < (int)oct.size() && oct[pos] == '0') ++pos;
    
    oct = oct.substr(pos);

    cout << oct << ENDL;

    return 0;
}