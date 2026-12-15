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
typedef double ld;
typedef pair<int, int> pii;
typedef pair<ld, ld> pdd;
typedef pair<ll, ll> pll;
typedef pair<pll, ll> plll;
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
    int n, p; cin>>n>>p;
    vll a(n);
    for0(i,n) cin>>a[i].fi>>a[i].se;

    map<plll, int> cnt;
    for0(i,n){
        ll x1 = a[i].fi, y1 = a[i].se;
        for0(j,n){
            if(i == j) continue;
            
            ll x2 = a[j].fi, y2 = a[j].se;
            ll u = 2ll*y2 - 2ll*y1, v = 2ll*x2 - 2ll*x1, w = y1*y1 - y2*y2 + x1*x1 - x2*x2;
            ll gc = __gcd(u, __gcd(v, w));
            u /= gc; v /= gc; w /= gc;
            if(u < 0){
                u *= -1;
                v *= -1;
                w *= -1;
            }
            else if(!u && v < 0){
                v *= -1;
                w *= -1;
            }
            else if(!u && !v) w *= -1;
            cnt[{{u, v}, w}]++;
        }
    }

    for(const auto& par : cnt){
        if((ll)par.se * 100LL >= (ll)p * (ll)n){
            cout<<"YES"<<endl;
            return;
        }
    }
    cout<<"NO"<<endl;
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
