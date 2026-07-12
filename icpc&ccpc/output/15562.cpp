#include<bits/stdc++.h>
using namespace std;

void solve()
{
    int a;
    cin>>a;
    if(a%2==0)
        cout<<2<<'\n'<<a/2<<' '<<a/2+1<<'\n'<<a/2+1<<' '<<a/2+2<<'\n';
    else
        cout<<2<<'\n'<<(a+1)/2<<' '<<(a+1)/2+1<<'\n'<<(a+1)/2+1<<<' '<<(a+1)/2+2<<<'\n';


}

int main()
{

    solve();
    return 0;
}