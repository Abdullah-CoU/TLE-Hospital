/*
|Fn  |   |1 1|^n-1   |F1|
|Fn-1| = |1 0|     * |F0|
Constaints: n<=1e18

Power function returns the value of |A|^n

*/

#include<bits/stdc++.h>
#define ll          long long
#define endl        '\n'
#define F           first
#define S           second
#define UNIQUE(v)   v.erase(unique(v.begin(), v.end()), v.end())
#define ms(a,b)     memset(a, b, sizeof(a))
#define MOD         1000000007
#define sz          200005
using namespace std;


vector<ll> Power(ll n)
{
    if(n == 1){
        vector<ll> v(4);
        v[0] = v[1] = v[2] = 1;
        v[3] = 0;
        return v;
    }
    vector<ll> v = Power(n/2);
    vector<ll> cur(4);
    //[A]^n/2*[A]^n/2
    cur[0] = (v[0] * v[0] + v[1] * v[2]) % MOD;
    cur[1] = (v[0] * v[1] + v[1] * v[3]) % MOD;
    cur[2] = (v[2] * v[0] + v[3] * v[2]) % MOD;
    cur[3] = (v[2] * v[1] + v[3] * v[3]) % MOD;
    if(n%2) // [A]^n-1 * [A]
    {
        v = cur;
        cur[0] = (v[0] + v[1]) % MOD;
        cur[1] = (v[0]) % MOD;
        cur[2] = (v[2] + v[3]) % MOD;
        cur[3] = (v[2]) % MOD;
    }
    return cur;
}

void Solve(int t)
{
    ll n;
    cin>> n;
    if(n<2)
    {
        cout<<n<<endl;
        return ;
    }
    vector<ll> v = Power(n-1);

    cout<< v[0] << endl;
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t, T = 1;
    cin>>T;
    for(t = 1; t <= T; t++)
        Solve(t);
    return 0;
}
