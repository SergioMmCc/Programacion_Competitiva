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
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vl;
typedef vector<string> vs;
typedef vector<bool> vb;
typedef vector<pii> vii;
typedef vector<pll> vll;
// #include<ext/pb_ds/assoc_container.hpp> // Poner arriba de #define int long long si lo hay
// using namespace __gnu_pbds;
// using indexed_set = tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INFL = 1000000000000000001;
const int INF = 1e9 + 1;
// const ll MOD = 1e9 + 7;

struct DSU {
    map<ll, ll> p, len; int comp; // p es el lider de cada nodo
    DSU(set<ll>& a) : comp(sz(a)) { 
        for(ll co : a) p[co] = co, len[co] = 1;
    }
    ll find(ll x) { return p[x] == x ? x : p[x] = find(p[x]); }
    bool join(ll a, ll b){
        if((a = find(a)) == (b = find(b))) return 0;
        if(len[a] < len[b]) swap(a, b);
        p[b] = a; len[a] += len[b]; --comp;
        return 1;
    }
};

ll conv(ll x, ll y){
    return x * 2000000001 + y;
}

void solver(){
    int n; cin>>n;
    map<ll, vl> xs, ys;
    set<ll> save;
    for1(i,n){
        ll x, y; cin>>x>>y; x += 1e9; y += 1e9;
        ll aux = conv(x, y);
        // cout<<"x -> "<<x<<" y -> "<<y<<" conv -> "<<aux<<endl;
        xs[x].pb(aux);
        ys[y].pb(aux);
        save.insert(aux);
    }

    DSU uf(save);
    for(const auto& par : xs){
        int m = sz(par.se);
        for1(i,m-1){
            uf.join(par.se[i-1], par.se[i]);
            // cout<<par.se[i]<<' '<<par.se[i-1]<<' '<<uf.comp<<endl;
        }
    }

    for(const auto& par : ys){
        int m = sz(par.se);
        for1(i,m-1){
            uf.join(par.se[i-1], par.se[i]);
            // cout<<par.se[i]<<' '<<par.se[i-1]<<' '<<uf.comp<<endl;
        }
    }

    cout<<uf.comp - 1<<endl;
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
