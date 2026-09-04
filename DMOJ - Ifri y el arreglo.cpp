/**
 * DMOJ - Ifri y el arreglo
 * Temática: Meet in the Middle + Two Pointer, Fuerza Bruta optimizada
 *
 * Idea: Dado un arreglo de n números (n ≤ 40) y un valor x, contar cuántos
 * subconjuntos del arreglo tienen suma exactamente x.
 *
 * Como n es hasta 40, enumerar todos los subconjuntos directamente tomaría
 * 2^40 operaciones, imposible. Se aplica Meet in the Middle:
 *   1. Dividir el arreglo en dos mitades de tamaño ~n/2.
 *   2. Para cada mitad, generar todas las sumas de subconjuntos posibles
 *      (2^(n/2) ≤ 2^20 ≈ 1e6). Se guardan en mapas de frecuencias:
 *        f1[suma] = cuántos subconjuntos de la primera mitad suman eso.
 *        f2[suma] = cuántos subconjuntos de la segunda mitad suman eso.
 *   3. Para cada entrada (v, f) en f1, se busca en f2 la suma x - v.
 *      Cada combinación de un subconjunto de la primera mitad con uno de
 *      la segunda mitad produce un subconjunto completo válido, por lo que
 *      se suma f * f2[x - v] al resultado.
 *
 * La complejidad es O(2^(n/2) * n) en tiempo y O(2^(n/2)) en memoria,
 * perfectamente viable para n = 40.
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
#define MAX_N 100100
#define SHIT 500
#define MAXTREE  (MAX_N << 2)
#define MOD 97654321
#define MAXLETTERS 52 // 26 mayúsculas + 26 minúsculas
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

unordered_map<int,int> calculate_frecuency(vector<int> sets){
    unordered_map<int,int> frecuency;
    int n = sets.size();
    int mask = 1 << n;

    for(int i=0;i<mask;i++){
        int sums = 0;
        for(int j=0;j<n;j++){
            if(i & (1<<j)){
                sums+= sets[j];
            }
        }
        frecuency[sums]++;

    }

    return frecuency;
}

vector<int> generate_subset_sums(vector<int> arr) {
    vector<int> sums(1, 0);
    for (int val : arr) {
        int current_size = sums.size();
        for (int i = 0; i < current_size; ++i) {
            sums.push_back(sums[i] + val);
        }
    }
    return sums;
}

signed main()
{
    PRESICION(2)
    READ_FILE
    //WRITE_FILE

    int n,x,y, answer=0;
    vector<int> s1,s2;

    cin>>n>>x;

    for(int i=0;i<n;i++){
        cin>>y;
        i < n/2 ? s1.push_back(y) : s2.push_back(y);
    }

    // unordered_map<int,int> f1 = calculate_frecuency(s1);
    // unordered_map<int,int> f2 = calculate_frecuency(s2);

    // for(auto it = f1.begin();it!=f1.end();it++){
    //     int v = it->first;
    //     int f = it->second;
    //     v = x - v;
    //     answer+= (f*f2[v]);
    // }


    vector<int> sums1 = generate_subset_sums(s1);
    vector<int> sums2 = generate_subset_sums(s2);

    sort(sums1.begin(), sums1.end());
    sort(sums2.begin(), sums2.end());

    int i = 0;
    int j = (int)sums2.size() - 1;

    while (i < (int)sums1.size() && j >= 0) {
        int current = sums1[i] + sums2[j];
        if (current == x) {
            int cnt1 = 1, cnt2 = 1;
            while (i + 1 < (int)sums1.size() && sums1[i+1] == sums1[i]) {
                i++;
                cnt1++;
            }
            while (j - 1 >= 0 && sums2[j-1] == sums2[j]) {
                j--;
                cnt2++;
            }
            answer += cnt1 * cnt2;
            i++;
            j--;
        } else if (current < x) {
            i++;
        } else {
            j--;
        }
    }

    cout<<answer<<ENDL;

    return 0;
}