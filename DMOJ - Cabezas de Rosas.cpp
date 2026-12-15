/**
 * DMOJ - Cabezas de Rosas (Sistema de riego)
 * Temática: Árboles, Recorrido DFS, Programación Dinámica, Corte mínimo
 *
 * Idea:
 *   El sistema de riego es un árbol enraizado en el nodo central. Cada nodo
 *   tiene exactamente una tubería de entrada (excepto la raíz) y las hojas
 *   del árbol son los aspersores. Hay que cerrar válvulas (cortar aristas)
 *   para que el agua no llegue desde la raíz a ningún aspersor, minimizando
 *   la suma de los esfuerzos de las válvulas cerradas.
 *
 *   Sea dp[u] el mínimo esfuerzo para desconectar todos los aspersores del
 *   subárbol de u respecto de u.
 *
 *   - Si u es un aspersor (hoja), no se puede desconectar dentro de su
 *     subárbol: dp[u] = INF. La única forma de separarlo es cortar la arista
 *     que lo une con su padre.
 *   - Si u es interno, para cada hijo v conectado por una válvula de costo w
 *     hay dos opciones:
 *         1) cerrar la válvula u-v, con costo w;
 *         2) no cerrarla y resolver el subárbol de v, con costo dp[v].
 *       La mejor opción para ese hijo es min(w, dp[v]).
 *     Como los subárboles de los hijos son independientes, se suman:
 *         dp[u] = suma sobre hijos v de min(w(u,v), dp[v]).
 *
 *   La respuesta es dp[raíz].
 *
 *   La implementación usa DFS recursivo. El campo `efforts` de cada nodo
 *   almacena dp[u]. Para las hojas se inicializa en LONG_LONG_MAX (que actúa
 *   como INF) y se devuelve tal cual; el padre toma el mínimo con el costo de
 *   la arista. Para los nodos internos se acumula la suma de los mínimos.
 *
 * Correctitud:
 *   Para cada arista padre-hijo, cualquier solución válida debe cortar esa
 *   arista o bien cortar todas las conexiones internas del subárbol del hijo.
 *   Esas dos alternativas son independientes entre subárboles distintos. Por
 *   tanto, elegir el mínimo en cada hijo y sumar produce el costo mínimo
 *   global. Las hojas no pueden resolverse internamente, por lo que su dp es
 *   INF y obligan a cortar la arista del padre.
 *
 * Complejidad:
 *   - Tiempo: O(N) por caso de prueba, pues cada arista se procesa una vez.
 *   - Espacio: O(N) para la lista de adyacencia y el arreglo de nodos.
 *   - Se procesan varios casos hasta el final del archivo (EOF).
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

struct Node {
	vector<pii> neigborns;
	int nNeigborns;
	int efforts;

	void reset() {
		this->neigborns.clear();
		this->efforts = LONG_LONG_MAX;
		this->nNeigborns = 0;
	}
};

Node graphs[1000];
int nnodes, root, u, v, w;

int solve(int node, int parent){
	if(graphs[node].nNeigborns == 1 && graphs[node].neigborns[0].first==parent)
		return graphs[node].efforts;
	else{
		int effort = 0;
		for(auto n : graphs[node].neigborns){
			if(n.first == parent) continue;

			int neffort = solve(n.first,node);
			neffort = min(neffort, n.second);
			effort+=neffort;
		}
		graphs[node].efforts = effort;
		return graphs[node].efforts;
	}
}

signed main() {
	//OPTIMIZAR_IO
	//PRESICION(0)
	READ_FILE
	//WRITE_FILE

	while (cin >> nnodes >> root) {
		for (int i = 1; i <= nnodes; i++) {
			graphs[i].reset();
		}

		for (int i = 1; i < nnodes; i++) {
			cin >> u >> v >> w;
			graphs[u].neigborns.push_back(make_pair(v, w));
			graphs[v].neigborns.push_back(make_pair(u, w));
			graphs[u].nNeigborns++;
			graphs[v].nNeigborns++;
		}

		cout<<solve(root,-1)<<ENDL;
	}

	return 0;
}
