/**
 * DMOJ - Rectángulo más Largo
 * Temática: Estructura de Datos, Pila Monótona
 *
 * Idea:
 *   Se tiene una secuencia de n edificios con alturas h[0..n-1]. Se debe
 *   encontrar el área máxima de un rectángulo formado por edificios
 *   consecutivos, donde la altura del rectángulo es el mínimo de las alturas
 *   de los edificios que lo forman:
 *
 *          area(i, j) = min(h[i..j]) * (j - i + 1)
 *
 *   Para cada edificio i, el mejor rectángulo que lo tiene como altura mínima
 *   se extiende hacia la izquierda hasta el primer edificio de altura menor
 *   que h[i], y hacia la derecha hasta el primer edificio de altura menor
 *   que h[i]. Si esos límites (excluidos) son L y R, el ancho es R-L-1 y el
 *   área es h[i] * (R-L-1).
 *
 *   Se usa una pila monótona creciente de índices. Se añaden dos centinelas
 *   de altura 0 (al inicio y al final) para vaciar la pila y calcular todas
 *   las áreas pendientes sin casos especiales:
 *
 *     - Al llegar a la posición i, mientras la altura de la cima de la pila
 *       sea mayor que H[i], esa cima ya no puede extenderse más a la derecha.
 *       Se extrae y se calcula su área usando como límite izquierdo el índice
 *       que queda debajo en la pila (o el centinela inicial si no queda
 *       ninguno) y como límite derecho i.
 *     - Luego se apila i.
 *
 *   El centinela final de altura 0 garantiza que al terminar el recorrido
 *   todas las barras se hayan procesado.
 *
 * Correctitud:
 *   Cada barra i se extrae de la pila exactamente cuando se encuentra la
 *   primera barra a su derecha con altura menor que h[i]. En ese momento, el
 *   índice que queda debajo en la pila es la primera barra a su izquierda con
 *   altura menor que h[i]. Por tanto, el ancho calculado es el máximo posible
 *   para el rectángulo de altura h[i]. Como todo rectángulo óptimo tiene como
 *   altura la de alguna barra (la más baja que cubre), el máximo sobre todas
 *   las barras es el área máxima del rectángulo.
 *
 * Complejidad:
 *   - Tiempo: O(n). Cada índice se apila y desapila a lo sumo una vez.
 *   - Espacio: O(n) para la pila y el arreglo con centinelas.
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

int largestRectangleArea(vector<int>& h) {
   int n = h.size();
   vector<int> H(n + 2, 0);
   for (int i = 0; i < n; i++) H[i + 1] = h[i];

   stack<int> st;
   int best = 0;
   for (int i = 0; i < n + 2; i++) {
      while (!st.empty() && H[st.top()] > H[i]) {
         int height = H[st.top()];
         st.pop();
         int width = i - (st.empty() ? 0 : st.top() + 1);
         best = max(best, 1LL * height * width);
      }
      st.push(i);
   }
   return best;
}

signed main() {
	OPTIMIZAR_IO
	//PRESICION(0)
	//READ_FILE
	//WRITE_FILE

	int n;
	cin>>n;
	vector<int> heigts(n);
	for(int i=0;i<n;i++) cin>>heigts[i];

	int answer = largestRectangleArea(heigts);
	cout<<answer<<ENDL;

	return 0;
}