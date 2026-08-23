/**
 * DMOJ - Números Runaround
 * Temática: Fuerza Bruta, Simulación
 *
 * Idea: Un número Runaround cumple:
 *   1. Todos sus dígitos son únicos (sin repetir).
 *   2. No contiene el dígito 0.
 *   3. Partiendo del primer dígito, si avanzamos tantas posiciones como indica
 *      el dígito actual, y repetimos hasta volver al inicio, debemos pasar
 *      exactamente por todos los dígitos una sola vez.
 *
 * Dado M, hallar el menor número Runaround > M.
 * Como los números Runaround son escasos y de longitud limitada (máx 9 dígitos
 * por restricción de unicidad), se puede iterar desde M+1 hacia adelante
 * probando cada número hasta encontrar el primero que cumpla.
 *
 * Verificación de Runaround:
 *   - Convertir el número a string.
 *   - Comprobar que todos los dígitos son distintos y no hay '0'.
 *   - Simular el recorrido: usar un arreglo de visitados. Empezar en índice 0.
 *     En cada paso, calcular nueva_pos = (pos_actual + digito) % longitud.
 *     Marcar el dígito como visitado. Si se pisa un dígito ya visitado y no
 *     se ha completado el ciclo, falla. Si se completa el ciclo y no se
 *     visitaron todos los dígitos, falla.
 *
 * Complejidad: peor caso ~ 10^7 iteraciones, pero en promedio mucho menor.
 * Suficiente para límites del problema (M < 10^9 aproximadamente).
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
#define MAX_N 1010
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2

using namespace std;

// Desplazamientos en 4 direcciones
const int dr[] = {1, -1, 0, 0};
const int dc[] = {0, 0, 1, -1};

bool is_runaround(int n) {
    string s = to_string(n);
    int len = s.size();


    vector<bool> digit_present(10, false);
    for (char c : s) {
        if (c == '0') return false;
        if (digit_present[c - '0']) return false;
        digit_present[c - '0'] = true;
    }


    vector<bool> visited(len, false);
    int pos = 0;
    int visited_count = 0;

    while (visited_count < len) {
        if (visited[pos]) return false;

        visited[pos] = true;
        visited_count++;

        int step = s[pos] - '0';
        pos = (pos + step) % len;
    }

    return pos == 0;
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE

    int M;
    cin >> M;

    int candidate = M + 1;
    while (!is_runaround(candidate)) candidate++;

    cout << candidate << ENDL;
    return 0;
}