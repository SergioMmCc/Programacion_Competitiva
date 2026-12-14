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
    int n, k; cin>>n>>k;
    if(k-1 > n){
        cout<<"NO"<<endl;
        return;
    }
    if(k == 1){
        cout<<"YES"<<endl<<k<<endl<<(1LL << n)<<endl;
        return;
    }
    if(k == 2){
        cout<<"YES"<<endl<<2<<endl<<1<<' '<<(1LL << n)+1<<endl;
        return;
    }

    vl ans(k-1);
    ans[0] = 1;
    ll last = 3;
    for1(i,k-2){
        ans[i] = last;
        last *= 2LL;
    }

    ll next = 1LL << n;
    for0(i,k-1) next ^= ans[i];

    while(next % 3 != 0){
        ans.pb(last);
        next ^= last;
        last *= 2LL;
    }

    ans.pb(next);
    cout<<"YES"<<endl<<sz(ans)<<endl;
    for0(i,sz(ans)){
        if(i) cout<<' ';
        cout<<ans[i];
    }
    cout<<endl;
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
