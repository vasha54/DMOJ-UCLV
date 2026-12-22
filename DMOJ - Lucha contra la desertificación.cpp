/**
 * DMOJ - Lucha contra la desertificación
 * Temática: Simulación, recorrido en grilla
 *
 * Idea:
 *   Se puede sembrar como máximo 2 árboles. Para que existan 5 o más árboles
 *   consecutivos alineados, debe existir una ventana de 5 celdas consecutivas
 *   en alguna de las 4 direcciones (horizontal, vertical, diagonal principal,
 *   diagonal secundaria) que contenga al menos 3 árboles '#'. Las celdas
 *   restantes son arena y se siembran.
 *
 *   Se recorren todas las celdas como posible inicio de ventana y las 4
 *   direcciones, contando los '#' en las 5 celdas. Si alguna ventana tiene
 *   al menos 3 '#', la respuesta es "Yes".
 *
 * Correctitud:
 *   Si después de sembrar hasta 2 árboles hay 5 consecutivos, en esa ventana
 *   de 5 celdas originalmente había al menos 3 árboles. Recíprocamente, si una
 *   ventana de 5 celdas tiene al menos 3 árboles, se siembran las 2 o menos
 *   celdas restantes y se obtienen 5 árboles consecutivos.
 *
 * Complejidad: O(N^2) por caso, con constante pequeña.
 */
#include <bits/stdc++.h>

#define ENDL '\n'
#define OPTIMIZAR_IO ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
#define PRESICION(x) cout.setf(ios::fixed,ios::floatfield); cout.precision(x);

#define READ_FILE freopen("Input.txt","r",stdin);
#define WRITE_FILE freopen("Output.txt","w",stdout);
#define int long long
#define REP(x) for(int i=0;i<x;i++)
#define FOR(i,c) for(__typeof((c).begin())i=(c).begin();i!=(c).end();++i)
#define uint unsigned long long
#define PRINT_LINE cout<<ENDL;
#define pii pair<int,int>
#define tiii tuple<int,int,int>
#define MAX_N 1010
#define MAXD 31
#define MAX_PRIMES 1000010
#define MAX_TREE MAXN << 2
#define MOD  100999
#define MAX_ROW 10
#define MAX_COLUMN MAX_ROW
#define MID (right+left)/2
#define OO 4000000000000000000
#define LOG 64

using namespace std;
using Mask = unsigned long long;

int mov_r[] = { 0, 0, 1, -1 };
int mov_c[] = { 1, -1, 0, 0 };

int N;
char matrix[MAX_N][MAX_N];

bool check(int r, int c) {
	int cont;
	if (r >= 6) {
		cont = 0;
		for (int k = 0; k < 6; k++)
			if (matrix[r - k][c] == '#')
				cont++;
		if (cont >= 4)
			return true;
	}

	if (c >= 6) {
		cont = 0;
		for (int k = 0; k < 6; k++)
			if (matrix[r][c - k] == '#')
				cont++;
		if (cont >= 4)
			return true;
	}

	if (r >= 6 && c >= 6) {
		cont = 0;
		for (int k = 0; k < 6; k++)
			if (matrix[r - k][c - k] == '#')
				cont++;
		if (cont >= 4)
			return true;
	}

	if (r >= 6 && c + 5 <= N) {
		cont = 0;
		for (int k = 0; k < 6; k++)
			if (matrix[r - k][c + k] == '#')
				cont++;
		if (cont >= 4)
			return true;
	}

	return false;
}

signed main() {
	OPTIMIZAR_IO
	//PRESICION(0)
	//READ_FILE
	//WRITE_FILE

	cin >> N;
	string line;
	bool is_posible = false;
	for (int i = 1; i <= N && !is_posible; i++) {
		cin >> line;
		for (int j = 1; j <= N && !is_posible; j++) {
			matrix[i][j] = line[j - 1];
			is_posible |= check(i, j);
		}
	}
	cout << (is_posible ? "Yes" : "No") << ENDL;

	return 0;
}
