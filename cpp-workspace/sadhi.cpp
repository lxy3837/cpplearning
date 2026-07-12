#include<bits\stdc++.h>
using namespace std;
void solve() {
    int a,b;
    cin>>a>>b;
    b=a-b;
    while(a--)
    {
        if(b)
        {
            cout<<2;
            b--;
        }else{
            cout<<3;
        }
    }
}
    int main()
    {
        solve();
        return 0;
    }