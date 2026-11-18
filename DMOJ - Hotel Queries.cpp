/**
 * DMOJ - Hotel Queries
 * Temática: Segment Tree, Búsqueda del primer elemento >= x
 *
 * Idea: Se mantiene un segment tree de máximos sobre las habitaciones libres
 * de cada hotel. Para cada grupo con r habitaciones, se busca el primer hotel
 * cuyo valor sea >= r. Si el máximo global es menor que r, no hay solución.
 * Para buscar el primer índice con valor >= r, se desciende por el árbol:
 *   - Si el hijo izquierdo tiene máximo >= r, ir a la izquierda.
 *   - En caso contrario, ir a la derecha.
 * Al encontrar la hoja, se imprime su índice y se actualiza restando r.
 *
 * Complejidad: O((n + m) log n).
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

int n, m;
int tree[4 * MAX_N];
int h[MAX_N];

void build(int node, int l, int r) {
    if (l == r) tree[node] = h[l];
    else{
        int mid = (l + r) / 2;
        build(node * 2, l, mid);
        build(node * 2 + 1, mid + 1, r);
        tree[node] = max(tree[node * 2], tree[node * 2 + 1]);
    }
}

void update(int node, int l, int r, int pos, long long val) {
    if (l == r) tree[node] = val;
    else{
        int mid = (l + r) / 2;
        if (pos <= mid) update(node * 2, l, mid, pos, val);
        else update(node * 2 + 1, mid + 1, r, pos, val);
        tree[node] = max(tree[node * 2], tree[node * 2 + 1]);
    }    
}

int firstAtLeast(int node, int l, int r, long long x) {
    if (tree[node] < x) return -1;
    if (l == r) return l;
    int mid = (l + r) / 2;
    if (tree[node * 2] >= x) return firstAtLeast(node * 2, l, mid, x);
    else return firstAtLeast(node * 2 + 1, mid + 1, r, x);
}


signed main() {
    OPTIMIZAR_IO
    //PRESICION(0)
    READ_FILE
    //WRITE_FILE

    cin >> n >> m;

    for (int i = 1; i <= n; ++i) {
        cin >> h[i];
    }

    build(1, 1, n);

    for (int i = 0; i < m; ++i) {
        long long r;
        cin >> r;

        int pos = firstAtLeast(1, 1, n, r);

        if (pos == -1) {
            cout << 0 << ' ';
        } else {
            cout << pos << ' ';
            h[pos] -= r;
            update(1, 1, n, pos, h[pos]);
        }
    }

    cout << ENDL;

    return 0;
}