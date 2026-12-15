#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define db(x) cerr<< #x<<" "<<x<<endl
#define for0(i,n) for(int i = 0; i < (int)n; i++)
#define for1(i,n) for(int i = 1; i <= (int)n; i++)
#define forlr(i,l,r) for(int i = (int)l; i <= (int)r; i++)
#define forn1(i,n) for(int i = (int)n; i > 0; i--)
#define forn0(i,n) for(int i = (int)(n) - 1; i >= 0; i--)
#define forrl(i,l,r) for(int i = (int)r; i >= (int)l; i--)
#define pb push_back
#define sz(a) ((int)a.size())
#define all(a) a.begin(), a.end()
#define fi first
#define se second
#define lb lower_bound
#define ub upper_bound
#define pqueue priority_queue
typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<int, pii> piii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vl;
typedef vector<string> vs;
typedef vector<bool> vb;
typedef vector<pii> vii;
typedef vector<piii> viii;
typedef vector<pll> vll;
// #include<ext/pb_ds/assoc_container.hpp> // Poner arriba de #define int long long si lo hay
// using namespace __gnu_pbds;
// using indexed_set = tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INFL = 1000000000000000001;
const int INF = 1e9 + 1;
// const ll MOD = 1e9 + 7;

void solver(){
    int n, m; cin>>n>>m;
    viii edj(m);
    for0(i,m){
        int x1, y1, x2, y2; cin>>x1>>y1>>x2>>y2;
        edj.pb({y1, {x1, x2}});
    }
    sort(all(edj));

    map<piii, piii> calc; // Grafo
    vi last(n+1);
    for(piii& e : edj){
        int y = e.fi, u = e.se.fi, v = e.se.se;
        calc[{1, {u, y}}] = {0, {v, y}};
        calc[{1, {v, y}}] = {0, {u, y}};
        
        calc[{0, {u, last[u]}}] = {1, {u, y}};
        last[u] = y;

        calc[{0, {v, last[v]}}] = {1, {v, y}};
        last[v] = y;
    }

    map<piii, int> ans;
    for1(i,n){
        piii coord = {0, {i, 0}};
        stack<piii> save;
        int aux = 0;
        while(1){
            if(ans.find(coord) != ans.end()) aux = ans[coord];
            else if(calc.find(coord) == calc.end()){
                save.push(coord);
                aux = coord.se.fi;
            }
            else{
                coord = calc[coord];
                continue;
            }

            cout<<aux<<endl;
            while(!save.empty()){
                ans[save.top()] = aux;
                save.pop();
            }
            break;
        }
    }
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    // freopen("name.in", "r", stdin);
	// freopen("name.out", "w", stdout);
    int t = 1;
    // cin>>t;
    while(t--){
        solver();
    }

    return 0;
}
