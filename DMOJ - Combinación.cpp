/**
 * DMOJ - Combinación
 * Temática: Simulación, aritmética modular
 *
 * Idea:
 *   La cerradura se abre si cada dial está a distancia circular <= 2 de
 *   alguna de las dos combinaciones (Arthur o maestra). Se marcan todas las
 *   configuraciones cercanas a cada combinación en un arreglo booleano y se
 *   cuentan las distintas.
 *
 * Correctitud:
 *   Para cada dial se generan los 5 valores dentro de distancia 2 usando
 *   aritmética modular. Se marcan los 5^3 = 125 triples para cada cerradura.
 *   El total de triples marcados es exactamente el número de configuraciones
 *   que abren la cerradura.
 *
 * Complejidad: O(1) por caso, pues se marcan como máximo 250 triples.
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
#define MAX_N 105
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

bool combinations[MAX_N][MAX_N][MAX_N];

vector<int> around(int x, int n) {
    vector<int> v;
    for (int d = -2; d <= 2; ++d) {
        int y = ((x + d - 1) % n + n) % n + 1;
        v.push_back(y);
    }
    return v;
}

signed main() {
	OPTIMIZAR_IO
	//PRESICION(0)
	//READ_FILE
	//WRITE_FILE

	for (int i = 1; i <= 100; i++)
		for (int j = 1; j <= 100; j++)
			for (int k = 1; k <= 100; k++)
				combinations[i][j][k] = false;

	int N, a, b, c, answer = 0;

	cin >> N;

	cin >> a >> b >> c;

	vector<int> A = around(a, N);
	vector<int> B = around(b, N);
	vector<int> C = around(c, N);

	for (int aa : A)
		for (int bb : B)
			for (int cc : C) {
				if (!combinations[aa][bb][cc])
					answer++;
				combinations[aa][bb][cc] = true;
			}

	cin >> a >> b >> c;

	A = around(a, N);
	B = around(b, N);
	C = around(c, N);

	for (int aa : A)
		for (int bb : B)
			for (int cc : C) {
				if (!combinations[aa][bb][cc])
					answer++;
				combinations[aa][bb][cc] = true;
			}

	cout << answer << ENDL;

	return 0;
}
