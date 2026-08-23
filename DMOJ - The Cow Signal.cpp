/**
* DMOJ - The Cow Signal
 * Temática: Simulación, Manipulación de cadenas
 *
 * Idea: Se tiene una figura de N filas y M columnas formada por caracteres
 * 'X' y '.'. Se debe amplificar la figura K veces en cada dirección, es
 * decir, cada carácter original se convierte en un bloque de K×K caracteres
 * iguales.
 *
 * Solución:
 * 1. Leer N, M, K y la matriz original.
 * 2. Para cada fila i de la matriz original:
 *    - Construir una cadena ampliada horizontalmente: por cada carácter c
 *      en la fila, concatenar K veces c.
 *    - Imprimir esa cadena ampliada K veces (una por cada copia vertical).
 *
 * Complejidad: O(N·M·K²) para generar la salida, suficiente para los límites
 * típicos (N, M, K ≤ 10).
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



signed main() {
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE

    int N, M, K;
    cin >> N >> M >> K;

    vector<string> original(N);
    for (int i = 0; i < N; i++) {
        cin >> original[i];
    }

    for (int i = 0; i < N; i++) {
        string expanded_row = "";
        for (int j = 0; j < M; j++) {
            expanded_row += string(K, original[i][j]);
        }
        for (int rep = 0; rep < K; rep++) {
            cout << expanded_row << ENDL;
        }
    }
    return 0;
}//
// Created by vasha on 7/19/26.
//