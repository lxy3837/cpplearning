 #include<bits/stdc++.h>
 //#define sc(x) scanf("%lld",%x)
 typedef long long ll;
 #define p 998244353
 //#define mn 30
 using namespace std;

 class Solution{
    
    public:
    ll power(int k,int t)
    {
        ll res = 1;
        while(t)
        {
            if(t&1) res = res*k%p;
            k = (ll)k*k%p; 
            t>>1;
        }
        return res;
    }

    void solve1(int a,int b)
    {
        
    }


    void solve2()
    {

    }

 };




 int main()
 {
    Solution obj;
    int a,b;
    cin>>a>>b;
    obj.solve1(a,b);


    return 0;
 }