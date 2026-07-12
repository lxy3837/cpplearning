#include<bits/stdc++.h>
#define ll long long
using namespace std;
#define MOD 998244353
vector<vector<char>> patterns={{'g','c','d'},{'g','d','c'},{'c','g','d'},{'c','d','g'},{'d','c','g'},{'d','g','c'}};
int x=0,y=0,z=0;
ll add=0;
ll dp_ans(vector<vector<char>> &vt,ll b);

ll numofpath(vector<vector<char>> &vt,ll b)
{
    add=0;
    x=0;y=0;z=0;
    return dp_ans(vt,b);
}

ll dp_ans(vector<vector<char>> &vt,ll b)
{
    x=(2*b-1)/3;
    y=2*(2*b-1)/3;
    z=2*b-1;
    
    for(auto pat:patterns) // 遍历每种模式
    {
        // 错误1修正：每种模式重新初始化dp数组（避免上一个模式残留）
        vector<vector<ll>> dp(b,vector<ll>(b, 0));
        
        char target0=pat[0];
        if(vt[0][0]!=target0) continue; // 起点不匹配，跳过该模式
        dp[0][0]=1; // 起点匹配，路径数1
        
        // i是t值（路径字符索引），从1到z-1（z=2b-1）
        for(ll i=1;i<z;i++)
        {
            for(ll j=0;j<=i;j++) // j是行号，k是列号（k=i-j）
            {
                ll k = i - j;
                
                // 错误3修正：边界判断（行j、列k必须在[0,b-1]内）
                if(j >= b || k >= b) continue;
                
                // 确定当前t=i对应的目标字符（逻辑不变）
                char target;
                if(i >=0 && i <x)          
                    target=pat[0];
                else if(i >=x && i <y)     
                    target=pat[1];
                else                    
                    target=pat[2];
                
                // 字符不匹配，路径数0
                if(vt[j][k]!=target)
                {
                    dp[j][k] = 0;
                    continue;
                }
                
                // 错误2修正：状态转移（dp[行][列]，上方=j-1行，左方=k-1列）
                ll val=0;
                if(j > 0) // 上方存在：行j-1，列k
                    val = (val + dp[j-1][k]) % MOD;
                if(k > 0) // 左方存在：行j，列k-1
                    val = (val + dp[j][k-1]) % MOD;
                
                dp[j][k] = val; // 赋值给当前行j、列k
            }
        }
        
        // 错误4修正：累加时取模，避免溢出
        add = (add + dp[b-1][b-1]) % MOD;
    }
    return add;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr); // 加速输入，避免大数据量超时
    
    ll a;
    cin>>a;
    for(ll i=0;i<a;i++)
    {
        ll b;
        cin>>b;
        vector<vector<char>> vt(b,vector<char>(b));  
        for(int i=0;i<b;i++) 
            for(int j=0;j<b;j++) 
                cin>>vt[i][j];
        cout<<numofpath(vt,b)<<endl;
    }
    return 0;
}