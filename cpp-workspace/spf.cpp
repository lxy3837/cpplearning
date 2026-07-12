#include<bits\stdc++.h>
using namespace std;
#define ll long long
void solve()
{
    ll a,b,c;
    cin>>a>>b>>c;
    if(b>c)
    {
        cout<<0<<'\n';
        return ;
    }
    cout<<c-b+1<<'\n';
}
int mian()
{
    int t;
    cin>>t;
    while(t--)
    {
        solve();
    }
    return 0;
}