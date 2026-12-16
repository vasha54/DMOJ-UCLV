/**
 * DMOJ - Bull in a China Shop
 * Temática: Fuerza bruta, máscaras de bits, traslaciones en cuadrícula
 *
 * Idea:
 *   La figura original es una cuadrícula N x N (N <= 8) con celdas '#'.
 *   Se tienen K piezas (K <= 10), también descritas en cuadrículas N x N.
 *   Se deben encontrar dos piezas distintas que, trasladándolas sin rotar ni
 *   voltear, cubran exactamente todas las celdas '#' de la figura original,
 *   sin solaparse y sin dejar celdas sin cubrir.
 *
 *   Como N <= 8, el tablero tiene a lo sumo 64 celdas. Cada conjunto de celdas
 *   se puede representar con un uint64_t (máscara de bits).
 *
 *   Para cada pieza:
 *     1. Se guardan las coordenadas de sus celdas '#'.
 *     2. Se prueban todas las traslaciones (dr, dc) que mantengan todas las
 *        celdas dentro de la cuadrícula y que caigan sobre celdas '#' de la
 *        figura original.
 *     3. Cada traslación válida genera una máscara de bits y se almacena en
 *        la lista de máscaras posibles de esa pieza.
 *
 *   Luego se prueban todos los pares de piezas i < j y todas sus máscaras.
 *   El par es solución si:
 *        (mask_i & mask_j) == 0
 *        (mask_i | mask_j) == originalMask
 *
 *   La solución es única, así que la primera pareja encontrada es la correcta.
 *
 * Correctitud:
 *   Si dos piezas reconstruyen la figura, existe una traslación de cada una
 *   que produce dos máscaras disjuntas cuya unión es exactamente la máscara
 *   original. El algoritmo prueba todas las traslaciones válidas y todos los
 *   pares, por lo que encuentra esa pareja. Recíprocamente, si encuentra dos
 *   máscaras disjuntas cuya unión es la original, entonces las piezas
 *   reconstruyen la figura correctamente.
 *
 * Complejidad:
 *   - Traslaciones por pieza: O(N^2 * celdas_pieza) <= O(64 * 64).
 *   - Pares de piezas y máscaras: O(K^2 * N^4), con K <= 10 y N <= 8.
 *   - En la práctica es muy pequeño.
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
#define MAX_N 100010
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

signed main() {
	OPTIMIZAR_IO
	//PRESICION(0)
	//READ_FILE
	//WRITE_FILE

	int N, K;
	cin >> N >> K;

	vector<string> original(N);
	for (int i = 0; i < N; ++i) {
		cin >> original[i];
	}

	Mask originalMask = 0;

	for (int r = 0; r < N; ++r) {
		for (int c = 0; c < N; ++c) {
			if (original[r][c] == '#') {
				int idx = r * N + c;
				originalMask |= (1ULL << idx);
			}
		}
	}

	vector<vector<pair<int, int>>> pieceCells(K);
	vector<int> minR(K, N), maxR(K, -1), minC(K, N), maxC(K, -1);

	for (int p = 0; p < K; ++p) {
		vector<string> grid(N);
		for (int i = 0; i < N; ++i) {
			cin >> grid[i];
		}

		for (int r = 0; r < N; ++r) {
			for (int c = 0; c < N; ++c) {
				if (grid[r][c] == '#') {
					pieceCells[p].push_back( { r, c });
					minR[p] = min(minR[p], r);
					maxR[p] = max(maxR[p], r);
					minC[p] = min(minC[p], c);
					maxC[p] = max(maxC[p], c);
				}
			}
		}
	}

	vector < vector < Mask >> masks(K);

	for (int p = 0; p < K; ++p) {
		if (pieceCells[p].empty())
			continue;

		int drMin = -minR[p];
		int drMax = N - 1 - maxR[p];
		int dcMin = -minC[p];
		int dcMax = N - 1 - maxC[p];

		for (int dr = drMin; dr <= drMax; ++dr) {
			for (int dc = dcMin; dc <= dcMax; ++dc) {
				Mask mask = 0;
				bool valid = true;

				for (auto [r, c] : pieceCells[p]) {
					int nr = r + dr;
					int nc = c + dc;

					if (nr < 0 || nr >= N || nc < 0 || nc >= N
							|| original[nr][nc] != '#') {
						valid = false;
						break;
					}

					int idx = nr * N + nc;
					mask |= (1ULL << idx);
				}

				if (valid) {
					masks[p].push_back(mask);
				}
			}
		}
	}

	for (int i = 0; i < K; ++i) {
		for (int j = i + 1; j < K; ++j) {
			for (int mi : masks[i]) {
				for (int mj : masks[j]) {
					if ((mi & mj) == 0 && (mi | mj) == originalMask) {
						cout << i + 1 << ' ' << j + 1 << ENDL;
						return 0;
					}
				}
			}
		}
	}

	return 0;
}
