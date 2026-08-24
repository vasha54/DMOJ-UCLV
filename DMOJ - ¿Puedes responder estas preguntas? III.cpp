/**
 * DMOJ - ¿Puedes responder estas preguntas? III
 * Temática: Árbol de Rango, Máximo subarreglo en rango
 *
 * Idea: Se tiene una secuencia A de N enteros (N ≤ 50000) y M consultas
 * (M ≤ 50000) de dos tipos:
 *   - 0 Y X : sustituir A[Y] por X (actualización puntual).
 *   - 1 X Y : consultar la máxima suma de un subarreglo contiguo dentro
 *              del intervalo [X, Y].
 *
 * Para responder eficientemente, se construye un segment rt donde cada
 * nodo guarda cuatro valores:
 *   sum    : suma total del segmento.
 *   pref   : máxima suma de un prefijo del segmento.
 *   suf    : máxima suma de un sufijo del segmento.
 *   best   : máxima suma de un subarreglo contiguo del segmento.
 *
 * La combinación de dos nodos left y right es:
 *   sum = left.sum + right.sum
 *   pref = max(left.pref, left.sum + right.pref)
 *   suf  = max(right.suf, right.sum + left.suf)
 *   best = max(left.best, right.best, left.suf + right.pref)
 *
 * La actualización puntual modifica la hoja y propaga hacia arriba.
 * La consulta de rango devuelve el nodo combinado resultante, y su
 * campo best es la respuesta.
 *
 * Complejidad: O(N + M log N). Suficiente para N, M ≤ 50000.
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

struct Node {
    long long sum, pref, suf, best;
};

vector<Node> rt;
vector<int> arr;
int N;


Node merge_nodes(const Node &left, const Node &right) {
    Node res;
    res.sum = left.sum + right.sum;
    res.pref = max(left.pref, left.sum + right.pref);
    res.suf = max(right.suf, right.sum + left.suf);
    res.best = max({left.best, right.best, left.suf + right.pref});
    return res;
}

void build(int node, int l, int r) {
    if (l == r) {
        rt[node].sum = rt[node].pref = rt[node].suf = rt[node].best = arr[l];
        return;
    }
    int mid = (l + r) / 2;
    build(node * 2, l, mid);
    build(node * 2 + 1, mid + 1, r);
    rt[node] = merge_nodes(rt[node * 2], rt[node * 2 + 1]);
}

void update(int node, int l, int r, int pos, int val) {
    if (l == r) {
        rt[node].sum = rt[node].pref = rt[node].suf = rt[node].best = val;
        return;
    }
    int mid = (l + r) / 2;
    if (pos <= mid)
        update(node * 2, l, mid, pos, val);
    else
        update(node * 2 + 1, mid + 1, r, pos, val);
    rt[node] = merge_nodes(rt[node * 2], rt[node * 2 + 1]);
}

Node query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        return rt[node];
    }
    int mid = (l + r) / 2;
    if (qr <= mid)
        return query(node * 2, l, mid, ql, qr);
    if (ql > mid)
        return query(node * 2 + 1, mid + 1, r, ql, qr);
    Node left = query(node * 2, l, mid, ql, qr);
    Node right = query(node * 2 + 1, mid + 1, r, ql, qr);
    return merge_nodes(left, right);
}

signed main()
{
    PRESICION(2)
    READ_FILE
    //WRITE_FILE

    cin >> N;
    arr.resize(N + 1);
    rt.resize(4 * N);

    for (int i = 1; i <= N; i++)
        cin >> arr[i];

    build(1, 1, N);

    int M;
    cin >> M;
    while (M--) {
        int type, x, y;
        cin >> type >> x >> y;

        if (type == 0) {
            update(1, 1, N, x, y);
        } else {
            Node ans = query(1, 1, N, x, y);
            cout << ans.best << ENDL;
        }
    }
    
    return 0; 
}