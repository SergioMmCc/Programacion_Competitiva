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

const int maxn = 1e8;
vl gauss(maxn);
void calcGauss(){
    ll num = 0;
    for1(i, maxn - 1){
        num++;
        gauss[i] = gauss[i-1] + (ll)i;
    }
}

int lentot;

int calc(ll idx){
    if(idx <= lentot) return (int)idx;

    idx -= lentot;

    ll g = lb(all(gauss), idx) - gauss.begin();
    ll r = 2*g - 1;
    ll pos = idx - gauss[g-1];
    return calc(r - pos + 1);
}

void solver(){
    string s; int st, len; cin>>s>>st>>len;
    string save = s;

    // PARTE 1
    st--;
    int mini = st + len;
    int idx = 0;
    while(sz(s) <= mini){
        string aux = "";
        forlr(i,idx,idx+idx) aux += s[i];
        reverse(all(aux));
        s += aux;
        idx++;
    }

    string ans = "";
    forlr(i,st,st+len-1) ans += s[i];
    cout<<ans<<endl;


    // PARTE 2

    calcGauss();
    lentot = sz(save);
    ll nextst = 1e14; nextst += st + 1;
    // cout<<nextst<<endl;
    
    for(ll i = nextst; i < nextst+len; i++){
        // cout<<"i -> "<<i<<" calc -> "<<calc(i)<<endl;
        cout<<save[calc(i) - 1];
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
