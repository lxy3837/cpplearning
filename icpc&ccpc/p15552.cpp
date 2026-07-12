#include<bits/stdc++.h>
using namespace std;
typedef long long int ll;


ll gcd(ll a,ll b)
{
    a=llabs(a);
    b=llabs(b);
    ll temp=0;
    while(b)
    {
        temp=b;
        b=a%b;
        a=temp;
    }
    return a;
}


void solve()
{
    ll a;
    cin>>a;
    vector<ll> A(a);

    for(int i=0;i<a;i++)
        cin>>A[i];
    
    ll g=0;
    for(ll num:A)
        g=::gcd(g,num);

    vector<ll> B(a);
    for(int i=0;i<a;i++)
        B[i]=A[i]/g;
    
    bool same=true;
    ll b0=B[0];
    for(ll num:B)
        if(b0!=num)
        {
            same=false;
            break;
        }
    if(same)
        cout<<"infinite"<<'\n';
    

    ll d=0
    for(ll num:B)
        d=::gcd(d,b0-num);
    
    cout<<g*d<<' '<<d<<'\n';



}



int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a;
    cin>>a;
    while(a--)
    {
        solve();
    }

}