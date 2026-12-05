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
typedef pair<pll, int> plli;
typedef vector<int> vi;
typedef vector<ll> vl;
typedef vector<string> vs;
typedef vector<bool> vb;
typedef vector<pii> vii;
typedef vector<pll> vll;
typedef vector<plli> vlli;
// #include<ext/pb_ds/assoc_container.hpp> // Poner arriba de #define int long long si lo hay
// using namespace __gnu_pbds;
// using indexed_set = tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>;

const ll INFL = 1000000000000000001;
const int INF = 1e9 + 1;
// const ll MOD = 1e9 + 7;

class segTree {
private:
    int size;
    vl lazy;
    vl tree;

    ll neutro = LLONG_MAX - 1;

    ll updateOp(ll a, ll b, ll len){
        if(b == neutro) return a;
        if(a == neutro) return b*len;
        return a + b*len;
    }
    ll calcOp(ll a, ll b){
        if(a == neutro) return b;
        if(b == neutro) return a;
        return a + b;
    }

    void applyUpdOp(ll &a, ll b, ll len){
        a = updateOp(a, b, len);
    }

    void propagate(int v, int tl, int tr){
        if(tr - tl == 1) return;
        int tm = (tr + tl) / 2;
        applyUpdOp(lazy[2*v + 1], lazy[v], 1);
        applyUpdOp(tree[2*v + 1], lazy[v], tm - tl);
        applyUpdOp(lazy[2*v + 2], lazy[v], 1);
        applyUpdOp(tree[2*v + 2], lazy[v], tr - tm);
        lazy[v] = neutro;
    }

    // [l, r)
    void update(int l, int r, ll val, int v, int tl, int tr){
        propagate(v, tl, tr);
        if(tl >= r || l >= tr) return;
        if(tl >= l && tr <= r){
            applyUpdOp(lazy[v], val, 1);
            applyUpdOp(tree[v], val, tr - tl);
            return;
        }
        
        int tm = (tl + tr) / 2;
        update(l, r, val, 2*v + 1, tl, tm);
        update(l, r, val, 2*v + 2, tm, tr);
        tree[v] = calcOp(tree[2*v + 1], tree[2*v + 2]);
    }

    // [l, r)
    ll calc(int l, int r, int v, int tl, int tr){
        propagate(v, tl, tr);
        if(tl >= r || l >= tr) return neutro;
        if(tl >= l && tr <= r) return tree[v];

        int tm = (tl + tr) / 2;
        ll m1 = calc(l, r, 2*v + 1, tl, tm);
        ll m2 = calc(l, r, 2*v + 2, tm, tr);
        return calcOp(m1, m2);
    }

    void build(vl& a, int v, int tl, int tr){ 
        if(tr == tl + 1){
            if(tl < sz(a)) tree[v] = a[tl];
            return;
        }
        int tm = (tr + tl) / 2;
        build(a, 2*v + 1, tl, tm);
        build(a, 2*v + 2, tm, tr);
        tree[v] = calcOp(tree[2*v + 1], tree[2*v + 2]);
    }

public:
    void init(int n){
        size = 1;
        while(size < n) size *= 2;
        lazy.assign(2*size, neutro);
        tree.assign(2*size, 0LL); // Change
    }
    void update(int l, int r, ll val){update(l, r, val, 0, 0, size);}
    ll calc(int l, int r){return calc(l, r, 0, 0, size);}
    void build(vl& a){build(a, 0, 0, size);}
};

void solver(int n, int d, int q){
    vll add(d+1);
    for1(i,d) cin>>add[i].fi>>add[i].se;
    vi comp(q);
    vlli qs(q);
    vl ans(q);
    for0(i,q){
        cin>>qs[i].fi.fi>>qs[i].fi.se; qs[i].se = i;
        comp[i] = qs[i].fi.se;
    }

    sort(all(comp));
    comp.erase(unique(all(comp)), comp.end());

    sort(all(qs));

    segTree st; st.init(sz(comp));
    int idx = 0;
    for1(i,d){
        ll k = add[i].fi, tot = add[i].se;
        st.update(0, sz(comp), tot/n);

        if(tot % n){
            ll last = (k + tot - 1) % n;
            int l = lb(all(comp), k) - comp.begin(), r = ub(all(comp), last) - comp.begin();
            if(last >= k) st.update(l, r, 1);
            else{
                st.update(l, sz(comp), 1);
                st.update(0, r, 1);
            }
        }

        while(idx < q && qs[idx].fi.fi == i){
            int wh = lb(all(comp), qs[idx].fi.se) - comp.begin();
            ans[qs[idx].se] = st.calc(wh, wh+1);
            idx++;
        }
    }

    for(ll x : ans) cout<<x<<endl;
}

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    // freopen("name.in", "r", stdin);
	// freopen("name.out", "w", stdout);
    int n, d, q;
    while(cin>>n>>d>>q){
        if(!n) break;
        solver(n, d, q);
    }

    return 0;
}
