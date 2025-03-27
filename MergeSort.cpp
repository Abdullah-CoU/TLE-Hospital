#include<bits/stdc++.h>
#define ll          long long
#define sz          200005
using namespace std;

int n, a[sz], temp[sz];

void mergesort(int lo, int hi)
{
    if(lo == hi) return;
    int mid = (lo+hi)/2;

    mergesort(lo, mid);
    mergesort(mid+1, hi);

    int i, j, k;
    for(i = lo, j = mid+1, k = lo; k <= hi; k++)
    {
        if(i == mid + 1)
            temp[k] = a[j++];
        else if(j == hi + 1)
            temp[k] = a[i++];
        else if(a[i] < a[j])
            temp[k] = a[i++];
        else
            temp[k] = a[j++];
    }

    for(k = lo; k <= hi; k++)
        a[k] = temp[k];
}
void Solve(int t)
{
    int i, j, ans =0, fg=0;
    cin>>n;
    for(i=1;i<=n;i++)
    {
        cin>>a[i];
    }
    mergesort(1, n);
    for(i = 1; i <= n; i++)
        cout<<a[i]<< ' ';
    cout<<endl;
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t,T=1;
    // cin>>T;
    for(t=1;t<=T;t++)
    {
        Solve(t);
    }
    return 0;
}
