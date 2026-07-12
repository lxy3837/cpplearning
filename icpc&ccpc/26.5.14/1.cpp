#include<bits/stdc++.h>
using namespace std;
#define ll long long

void solve()
{
    ll a,b,c;
    cin>>a>>b>>c;
    if(a-c<=0)
    {
        cout<<a*3+(c-a+b)*6<<'\n';
    }else{
        a=a-c;
        if(a-b<=0)
        {
            cout<<c*4+(b-a)*5+b*6<<'\n';
        }else{
            cout<<a*5+c*4<<'\n';
        }
    }
}


int main()
{
    int t;
    cin>>t;
    while(t--)
    {
        solve();
    }
    return 0;
} 