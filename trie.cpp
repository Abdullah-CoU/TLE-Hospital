// #include<bits/stdc++.h>
// #define ll      long long
// #define MOD     1000000007
// #define sz      200005
// #define endl    '\n'
// using namespace std;

// string s;
// int node[sz][26];
// int isword[sz];
// int nnode;

// void Init()
// {
//     int root = 0;
//     nnode = 0;
//     for(int i = 0; i < 26; i++)
//     {
//         node[root][i] = -1;
//     }
// }

// void insert(){
//     cin>>s;
//     int len = s.size();
//     int now = 0;
//     for(int i = 0; i < len; i++)
//     {
//         if(node[now][s[i] - 'a'] == -1)
//         {
//             node[now][s[i] - 'a'] = ++nnode;
//             for(int j = 0; j < 26; j++)
//                 node[nnode][j] = -1;
//         }
//         now = node[now][s[i] - 'a'];
//     }
//     isword[now] = 1;
// }

// bool isfound(string pattern){
//     int now = 0;
//     for(int i = 0;i< pattern.size(); i++)
//     {
//         if(node[now][pattern[i] - 'a'] == -1)
//             return 0;
//         now = node[now][pattern[i] - 'a'];
//     cout<< now<< endl;
//     }
//     return isword[now];
// }
// void Solve(int t)
// {
//     int n;
//     cin>>n;
//     Init();
//     while(n--)
//         insert();

//     string pattern;
//     cin>>pattern;
//     // cout<< isfound(pattern) << endl;
//     cout<<(isfound(pattern) ? "Found\n" : "Not Found\n");

// }

// int main()
// {
//     ios::sync_with_stdio(0);
//     cin.tie(0);
//     int t,T=1;
//     // cin>>T;
//     for(t=1;t<=T;t++)
//     {
//         Solve(t);
//     }
//     return 0;
// }
/*
8
a
ant
art
and
on
onto
owl
table

on
*/

#include<bits/stdc++.h>
#define ll                  long long
#define endl                '\n'
#define F                   first
#define S                   second
#define all(a)              (a.begin()),(a.end())
#define UNIQUE(X)           (X).erase(unique(all(X)),(X).end())
#define SORT_UNIQUE(c)      (sort(c.begin(),c.end()), c.resize(distance(c.begin(),unique(c.begin(),c.end()))))
#define ms(a,b)             memset(a, b, sizeof(a))
#define Input               freopen("in.txt","r",stdin)
#define Output              freopen("out.txt","w",stdout)
#define MOD                 1000000007
#define sz                  200005
using namespace std;

const int N = 1e5 + 5;

int to[N][26]; /// N = # of nodes in trie
int tot_nodes = 1;
int cnt[N]; /// # of strings that ends in the subtree of u

void add_string(string &s)
{
    int cur = 1;///root node
    for (int i = 0; i < s.size(); i++)
    {
        int ch = s[i] - 'a';
        if (!to[cur][ch])
            to[cur][ch] = ++tot_nodes;
        cur = to[cur][ch];
        cnt[cur] ++;
    }
}
int Query(string &t)
{
    int cur = 1;
    for (int i = 0; i < t.size(); i++)
    {
        int ch = t[i] - 'a';
        if (!to[cur][ch]) return 0;
        cur = to[cur][ch];
    }
    return cnt[cur];
}
void Solve(int t)
{
    ;
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t, T = 1;
    cin >> T;
    for (t = 1; t <= T; t++)
        Solve(t);
    return 0;
}
