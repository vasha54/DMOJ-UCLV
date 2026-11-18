/*
 * DMOJ - Advertisement
 * Temática: Pila monótona, Histograma, Rectángulo máximo
 *
 * Idea: La valla es un histograma donde cada tablero tiene ancho 1 y altura
 * k[i]. Se busca el área máxima de un rectángulo contenido completamente
 * dentro del histograma.
 *
 * Para cada tablero i, el mejor rectángulo que tiene a k[i] como altura mínima
 * se extiende hacia la izquierda hasta la primera barra de altura menor que
 * k[i], y hacia la derecha hasta la primera barra de altura menor que k[i].
 * Si esos límites (excluidos) son L y R, el ancho es R - L - 1 y el área es
 * k[i] * (R - L - 1).
 *
 * Se usa una pila monótona creciente de índices. Se añaden dos centinelas de
 * altura 0 (al inicio y al final) para vaciar la pila y calcular todas las
 * áreas pendientes sin casos especiales:
 *
 *   - Al llegar a i, mientras la altura de la cima sea mayor que H[i], esa
 *     cima ya no puede extenderse más a la derecha. Se extrae y se calcula su
 *     área usando como límite izquierdo el índice que queda debajo en la pila
 *     (o el centinela inicial si no queda ninguno) y como límite derecho i.
 *   - Luego se apila i.
 *
 * El centinela final (altura 0) garantiza que al terminar el recorrido todas
 * las barras se hayan procesado.
 *
 * Complejidad: O(n) en tiempo, pues cada índice se apila y desapila a lo sumo
 * una vez. Espacio O(n) para la pila.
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

long long largestRectangleArea(vector<int>& h) {
    int n = h.size();
    vector<int> H(n + 2, 0); 
    for (int i = 0; i < n; i++) H[i + 1] = h[i];
		
    stack<int> st;
    long long best = 0;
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
    READ_FILE
    //WRITE_FILE

    int n, answer;
    cin>>n;
    vector<int> heigths(n);
    for(int i=0;i<n;i++) cin>>heigths[i];

    answer = largestRectangleArea(heigths);

    cout<<answer<<ENDL;

    return 0;
}