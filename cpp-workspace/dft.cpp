#include<bits/stdc++.h>
#define ll long long
using namespace std;
const double PI = acos(-1.0);

using Complex = complex<double>;

/*
    fft的练习

*/
vector<ll> solve(vector<int> vt1, vector<int> vt2)
{
    vector<Complex> fa(vt1.begin(),vt1.end()),fb(vt2.begin(),vt2.end());
    int n=1;
    while(n<(int)vt1.size()+(int)vt2.size()-1) n<<=1;
    fa.resize(n);
    fb.resize(n);



    vector<ll> vt3;







    return vt3;
}



int main()
{

    vector<int> vt1={1,2};
    vector<int> vt2={1,2,1};
    vector<ll> vt3=solve(vt1,vt2);
    for(auto vt:vt3) cout<<vt<<" ";
    cout<<endl;

    return 0;
}