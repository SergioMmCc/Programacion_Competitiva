#include<bits/stdc++.h>
using namespace std;
#define endl '\n'
#define int long long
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
const ll mod = 998244353;

vl fact(3e5 + 1), take(3e5 + 1);
void calc(){
    fact[0] = 1;
    for1(i,3e5) fact[i] = (fact[i-1] * (ll)i) % mod;
    take[2] = 2;
    forlr(i, 3, 3e5) take[i] = take[i-1] * (ll)((ll)i-1LL) % mod;
}

void solver(){
    map<int, int> freq;
    int n; cin>>n;
    for0(i,n){
        int num; cin>>num;
        freq[num]++;
    }

    ll ans = fact[n] * n % mod;
    for(auto& par : freq){
        ll gauss = ((ll)par.se * ((ll)par.se - 1LL)) / 2LL;
        gauss %= mod;
        ans = (ans + mod - (gauss * take[n] % mod)) % mod;
    }
    cout<<ans<<endl;
    // cout<<fact[3e5]<<' '<<take[3e5]<<endl;
}

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    // freopen("name.in", "r", stdin);
	// freopen("name.out", "w", stdout);
    calc();
    int t = 1;
    cin>>t;
    while(t--){
        solver();
    }

    return 0;
}
