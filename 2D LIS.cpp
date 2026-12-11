/**
 * LOJ Bears
 * https://lightoj.com/problem/bears
 **/


#include<bits/stdc++.h>
#define ll          long long
#define nl          '\n'
#define F           first
#define S           second
#define pb          push_back
#define all(a)      (a.begin()),(a.end())
#define Input       freopen("in.txt","r",stdin)
#define Output      freopen("out.txt","w",stdout)
#define PI          2*acos(0.0)
#define int128      __int128
#define gcd         __gcd
#define pii         pair<int,int>
#define MOD         1000000007
#define dbg(x)      cerr << #x << " = " << x << '\n'
#define UNIQUE(X)   (X).erase(unique(all(X)),(X).end())
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
template<typename T> using orderset = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;



const int N = 2e5 + 5;

int n, a[N];
vector<pii> v;

int LIS()
{
    // we have to find the LIS of vector v here

    sort(all(v), [&](pii a, pii b) {
        if (a.F == b.F) return a.S > b.S;
        return a.F < b.F;
    });

    vector<int> lis;

    for (auto [h, w] : v)
    {
        auto it = lower_bound(all(lis), w);

        if (it == lis.end())
            lis.pb(w);
        else
            *it = w;
    }

    return lis.size();
}
void Solve()
{
    int i, j, ans = 0, fg = 0;
    cin >> n;
    v.clear();
    vector<int> ara;
    for (i = 1; i <= n; i++)
    {
        cin >> a[i];
        ara.push_back(a[i]);
    }
    sort(all(ara));
    UNIQUE(ara);
    for (i = 0; i < ara.size(); i++) {
        for (j = 1; j * j <= ara[i]; j++) {
            if (ara[i] % j == 0) {
                v.push_back({j, ara[i] / j});
                if (j != ara[i] / j)
                    v.push_back({ara[i] / j, j});
            }
        }
    }
    ans = LIS();
    cout << ans << endl;
}

int32_t main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t, T = 1;
    cin >> T;
    for (t = 1; t <= T; t++) {
        cout << "Case " << t << ": ";
        Solve();
    }
    return 0;
}

