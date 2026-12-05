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

void solver(){
    int n; cin>>n;
    vi a(n);
    vi ps(n), ss(n);
    vector<vi> bit(7);
    int sum = 0;
    vb save(128);
    vb vis(128);
    for0(i,n){
        cin>>a[i];
        sum |= a[i];
        for0(j,7){
            if(a[i] & (1 << j)) bit[j].pb(a[i]);
        }

        if(vis[a[i]]) continue;
        vis[a[i]] = 1;
        int mask = a[i];
        for(int submask = mask; submask != 0; submask = (submask - 1) & mask){
            save[submask] = 1;
        }
    }
    
    vi mini(128, INF); mini[0] = 0;
    for0(i,128){
        if(save[i]) mini[i] = 1;
        for0(j,128){
            mini[i | j] = min(mini[i | j], mini[i] + mini[j]);
        }
    }

    int need = n;
    for0(j,7){
        if(bit[j].empty()) continue;
        int num = 0;
        for(int x : bit[j]) num |= x;
        bool cond = 1;
        int aux = 0;
        forlr(k,j+1,6){
            if((sum & (1 << k)) && !(num & (1 << k))){
                aux += 1 << k;
            }
        }

        // cout<<"sum -> "<<sum<<" num -> "<<num<<" mini -> "<<mini[num]<<" sz -> "<<sz(bit[j])<<endl;
        need = min(need, sz(bit[j]) + mini[aux]);
    }

    cout<<n-need<<endl;
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    // freopen("name.in", "r", stdin);
	// freopen("name.out", "w", stdout);
    int t = 1;
    cin>>t;
    while(t--){
        solver();
    }

    return 0;
}
