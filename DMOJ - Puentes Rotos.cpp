/**
 * DMOJ - Puentes Rotos
 * Temática: DSU (Union-Find), procesamiento inverso, conteo de pares
 *
 * Idea:
 *   Hay n islas y m puentes. El puente i se derrumba en orden 1..m.
 *   Después de cada derrumbe se debe reportar la "inconveniencia": cantidad
 *   de pares (a,b), con a<b, que ya no están conectados usando los puentes
 *   restantes.
 *
 *   Eliminar aristas es difícil con DSU, pero agregarlas es natural. Por eso
 *   se procesan los derrumbes en orden inverso: desde el último puente hasta
 *   el primero.
 *
 *   Sean:
 *       totalPares = n*(n-1)/2
 *       conectados = cantidad de pares que SÍ están conectados actualmente
 *
 *   Entonces:
 *       inconveniencia = totalPares - conectados
 *
 *   Al unir dos componentes de tamaños a y b, se conectan exactamente a*b
 *   pares nuevos entre ellas. Por eso:
 *       conectados += a*b
 *
 *   Procesamiento inverso:
 *      - Inicialmente, después de que se derrumban los m puentes, no queda
 *        ningún puente. Entonces conectados = 0 e inconveniencia = totalPares.
 *        Ese es el estado después del derrumbe m.
 *      - Luego se agrega el puente m, después el m-1, etc. Antes de agregar
 *        el puente i, el estado corresponde a "después de que se derrumbó el
 *        puente i". Guardamos la inconveniencia en ans[i].
 *
 *   El arreglo ans[1..m] contiene las respuestas en el orden pedido.
 *
 * Correctitud:
 *   En el procesamiento inverso, cuando ya se agregaron los puentes
 *   i+1..m, el DSU representa exactamente las componentes conexas que quedan
 *   después de que se derrumbó el puente i. La cantidad de pares conectados
 *   se mantiene sumando a*b al unir componentes, que es el número exacto de
 *   pares nuevos que quedan conectados. Por tanto, totalPares - conectados
 *   es exactamente el número de pares desconectados en ese estado.
 *
 * Complejidad:
 *   - Tiempo: O((n + m) * alpha(n)) por las operaciones de DSU.
 *   - Espacio: O(n + m) para DSU y los arreglos de puentes y respuestas.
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
#define MAX_N 2010
#define MAXD 31
#define MAX_PRIMES 2000010
#define MAX_TREE MAXN << 2
#define MOD  100999
#define MAX_ROW 10
#define MAX_COLUMN MAX_ROW
#define MID (right+left)/2
#define OO 4000000000000000000
#define LOG 64

using namespace std;

int mov_r[] = { 0, 0, 1, -1 };
int mov_c[] = { 1, -1, 0, 0 };

struct DSU {
	vector<int> parent, sz;

	DSU(int n) {
		parent.resize(n + 1);
		sz.assign(n + 1, 1);
		for (int i = 1; i <= n; ++i)
			parent[i] = i;
	}

	int findRoot(int x) {
		while (parent[x] != x) {
			parent[x] = parent[parent[x]];
			x = parent[x];
		}
		return x;
	}

	int unite(int a, int b) {
		a = findRoot(a);
		b = findRoot(b);

		if (a == b)
			return 0;

		if (sz[a] < sz[b])
			swap(a, b);

		int nuevosPares = 1LL * sz[a] * sz[b];

		parent[b] = a;
		sz[a] += sz[b];

		return nuevosPares;
	}
};

signed main() {
	OPTIMIZAR_IO
	//PRESICION(0)
	//READ_FILE
	//WRITE_FILE

	int n, m;
	cin >> n >> m;

	vector<int> A(m), B(m);

	for (int i = 0; i < m; ++i) {
		cin >> A[i] >> B[i];
	}

	int totalPares = 1LL * n * (n - 1) / 2;
	int conectados = 0;

	vector<int> ans(m + 1, 0);

	DSU dsu(n);


	ans[m] = totalPares;


	for (int i = m - 1; i >= 0; --i) {
		conectados += dsu.unite(A[i], B[i]);
		ans[i] = totalPares - conectados;
	}

	for (int i = 1; i <= m; ++i) {
		cout << ans[i] << ENDL;
	}

	return 0;
}
