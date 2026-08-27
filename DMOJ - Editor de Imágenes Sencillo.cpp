/**
 * DMOJ - Editor de Imágenes Sencillo
 * Temática: Implementación, Matrices, Simulación
 *
 * Idea: Se debe implementar un editor básico de imágenes monocromáticas.
 * La imagen se representa como una matriz cuadrada N x N. Las coordenadas
 * se dan como (x,y) donde x es columna e y es fila, ambas desde 0.
 * Operaciones:
 *   PAINT x1 y1 x2 y2 color : rellena el rectángulo [x1..x2]x[y1..y2]
 *   LINE coord color HORIZONTAL|VERTICAL : pinta una fila o columna completa
 *   HMIRROR : refleja horizontalmente (invierte columnas)
 *   ROTATE 90|180|270 : rota la imagen en sentido horario
 *   PRINT : imprime la matriz
 *   EXIT : termina
 *
 * Se leen las operaciones por línea, reemplazando comas por espacios para
 * parsear correctamente las coordenadas "x,y".
 *
 * Complejidad: O(área de operación) por operación; N <= 128, por lo que
 * todas las operaciones son eficientes.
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

int N;
vector<vector<int>> img;

void rotate90() {
    vector<vector<int>> nueva(N, vector<int>(N));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            nueva[j][N - 1 - i] = img[i][j];
        }
    }
    img = nueva;
}

void paint(int x1, int y1, int x2, int y2, int color) {
    for (int y = y1; y <= y2; ++y) {
        for (int x = x1; x <= x2; ++x) {
            img[y][x] = color;   // img[fil][col]
        }
    }
}

void line(int coord, int color, const string &dir) {
    if (dir == "HORIZONTAL") {
        for (int x = 0; x < N; ++x) {
            img[coord][x] = color;
        }
    } else if (dir == "VERTICAL") {
        for (int y = 0; y < N; ++y) {
            img[y][coord] = color;
        }
    }
}

void hmirror() {
    for (int y = 0; y < N; ++y) {
        reverse(img[y].begin(), img[y].end());
    }
}

void printImage() {
    for (int y = 0; y < N; ++y) {
        for (int x = 0; x < N; ++x) {
            if (x > 0) cout << ' ';
            cout << img[y][x];
        }
        cout << ENDL;
    }
    cout << ENDL;
}


signed main()
{
    PRESICION(2)
    READ_FILE
    //WRITE_FILE

    cin >> N;
    img.assign(N, vector<int>(N));

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cin >> img[i][j];
        }
    }

    string lineStr;
    getline(cin, lineStr); 

    while (getline(cin, lineStr)) {
        for (char &c : lineStr) {
            if (c == ',') c = ' ';
        }
        stringstream ss(lineStr);
        string op;
        ss >> op;

        if (op == "PAINT") {
            int x1, y1, x2, y2, color;
            ss >> x1 >> y1 >> x2 >> y2 >> color;
            paint(x1, y1, x2, y2, color);
        }
        else if (op == "LINE") {
            int coord, color;
            string dir;
            ss >> coord >> color >> dir;
            line(coord, color, dir);
        }
        else if (op == "HMIRROR") {
            hmirror();
        }
        else if (op == "ROTATE") {
            int angle;
            ss >> angle;
            if (angle == 90) rotate90();
            else if (angle == 180) { rotate90(); rotate90(); }
            else if (angle == 270) { rotate90(); rotate90(); rotate90(); }
        }
        else if (op == "PRINT") {
            printImage();
        }
        else if (op == "EXIT") {
            break;
        }
    }
    
    return 0; 
}