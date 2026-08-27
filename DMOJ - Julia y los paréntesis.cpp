/**
 * DMOJ - Julia y los paréntesis
 * Temática: Segment Tree , Greedy
 *
 * Idea: Se tiene una secuencia S de paréntesis (1 <= |S| <= 100000) y tres
 * constantes: openCost (costo de cambiar un '(' por ')'), closeCost (costo
 * de cambiar un ')' por '(') y K (cantidad máxima de paréntesis que se
 * pueden cambiar). Hay dos tipos de consultas:
 *   change(pos): invierte el paréntesis en la posición pos.
 *   cost(a, b) : calcula el costo mínimo para balancear el rango [a, b],
 *                o "Impossible" si no se puede con a lo sumo K cambios.
 *
 * Cada nodo del segment tree guarda un par (open, close): la cantidad de
 * '(' y ')' que quedan SIN EMPAREJAR en ese rango luego de cancelar, de
 * izquierda a derecha, todas las parejas "(" ... ")" válidas. Al fusionar
 * dos nodos, las parejas que se cancelan entre el sobrante de aperturas
 * del hijo izquierdo y el sobrante de cierres del hijo derecho son
 * matched = min(izq.open, der.close):
 *      open  = izq.open  + der.open  - matched
 *      close = izq.close + der.close - matched
 *
 * Puede demostrarse (análisis greedy de balance) que, si al final quedan
 * c cierres sobrantes y o aperturas sobrantes en el rango consultado, el
 * número mínimo de cambios para balancear es:
 *      ceil(c / 2) + ceil(o / 2)
 * porque los c cierres sobrantes siempre preceden a los o aperturas
 * sobrantes (forma ")...)(...("), y cualquier prefijo de cierres exige
 * cambiar uno de cada dos para no volverse negativo, y de forma simétrica
 * para el sufijo de aperturas.
 *
 * Si el largo del rango es impar, es imposible balancearlo (todo
 * paréntesis balanceado tiene largo par). Si los cambios necesarios
 * superan K, también es "Impossible". En caso contrario el costo es:
 *      ceil(c/2) * closeCost + ceil(o/2) * openCost
 *
 * change(pos) es una actualización puntual en el segment tree.
 * Complejidad: O((|S| + Q) log |S|).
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
#define MAX_N 100005
#define MAX_TREE MAX_N << 2
#define MOD  1000000007
#define MID (right+left)/2

using namespace std;

struct Node {
    int open, close; // paréntesis '(' y ')' sin emparejar en el rango
};

int n, Q, openCost, closeCost, K;
char arr[MAX_N];
Node tree_[MAX_TREE];

inline Node merge(const Node &a, const Node &b) {
    int matched = min(a.open, b.close);
    Node r;
    r.open  = a.open  + b.open  - matched;
    r.close = a.close + b.close - matched;
    return r;
}

void build(int node, int left, int right) {
    if (left == right) {
        tree_[node] = (arr[left] == '(') ? Node{1, 0} : Node{0, 1};
        return;
    }
    build(2 * node, left, MID);
    build(2 * node + 1, MID + 1, right);
    tree_[node] = merge(tree_[2 * node], tree_[2 * node + 1]);
}

void update(int node, int left, int right, int pos) {
    if (left == right) {
        tree_[node] = (arr[left] == '(') ? Node{1, 0} : Node{0, 1};
        return;
    }
    if (pos <= MID) update(2 * node, left, MID, pos);
    else update(2 * node + 1, MID + 1, right, pos);
    tree_[node] = merge(tree_[2 * node], tree_[2 * node + 1]);
}

Node query(int node, int left, int right, int ql, int qr) {
    if (qr < left || right < ql) return Node{0, 0};
    if (ql <= left && right <= qr) return tree_[node];
    Node l = query(2 * node, left, MID, ql, qr);
    Node r = query(2 * node + 1, MID + 1, right, ql, qr);
    return merge(l, r);
}

signed main() {
    OPTIMIZAR_IO
    //PRESICION(2)
    READ_FILE
    //WRITE_FILE

    string s;
    cin >> s;
    n = (int)s.size();
    for (int i = 1; i <= n; i++) arr[i] = s[i - 1];

    cin >> Q >> openCost >> closeCost >> K;

    build(1, 1, n);

    while (Q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int pos;
            cin >> pos;
            arr[pos] = (arr[pos] == '(') ? ')' : '(';
            update(1, 1, n, pos);
        } else {
            int a, b;
            cin >> a >> b;
            int len = b - a + 1;
            if (len % 2 != 0) {
                cout << "Impossible" << ENDL;
                continue;
            }
            Node res = query(1, 1, n, a, b);
            int c = res.close, o = res.open;
            int x = (c + 1) / 2; // cambios de ')' sobrante -> '('
            int y = (o + 1) / 2; // cambios de '(' sobrante -> ')'
            int flips = x + y;
            if (flips > K) {
                cout << "Impossible" << ENDL;
            } else {
                int cost = x * closeCost + y * openCost;
                cout << cost << ENDL;
            }
        }
    }

    return 0;
}