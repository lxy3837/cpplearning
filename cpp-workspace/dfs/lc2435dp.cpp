#include<bits/stdc++.h>
typedef long long ll;
using namespace std;

class Solution {
public:

    int ans=0;
    int x=0,y=0;
    int r=0;
    ll add=0;
    const ll MOD = 1e9+7;
    vector<vector<vector<ll>>> memo;
    int rows,clos;
    int numberOfPaths(vector<vector<int>>& grid, int k) {    
        r=k;
        ans = 0;
        x = 0;
        y = 0;
        add = 0;
        rows=grid.size();
        clos=grid[0].size();
        memo.resize(rows,vector<vector<ll>>(clos,vector<ll>(k,-1)));
        return def(grid);
    }

    ll def(vector<vector<int>>& grid)
    {

        int m=grid[0].size()-1;
        int n=grid.size()-1;
        add+=grid[x][y];
         int mod = add % r;

        // 1. 终止条件：到达右下角（保持不变）
        if(x == n && y == m)
        {
            ll res = (mod == 0) ? 1 : 0; // 模为0则是合法路径，计数1
            add -= grid[x][y]; // 回溯（保持不变）
            return res;
        }

        // 2. 记忆化核心：如果该状态已计算过，直接返回结果（不重复递归）
        if(memo[x][y][mod] != -1)
        {
            add -= grid[x][y]; // 回溯（必须恢复状态）
            return memo[x][y][mod];
        }

        ll total = 0; // 记录当前状态的总合法路径数

        // 3. 向右移动（你的原有逻辑，保持不变）
        if(y < m)
        {
            y++;
            total = (total + def(grid)) % MOD; // 累加向右的路径数
            y--;
        }

        // 4. 向下移动（你的原有逻辑，保持不变）
        if(x < n)
        {
            x++;
            total = (total + def(grid)) % MOD; // 累加向下的路径数
            x--;
        }

        // 5. 记忆化：存储当前状态的结果（供后续复用）
        memo[x][y][mod] = total;
        // 你的原有逻辑：回溯（保持不变）
        add -= grid[x][y];

        return total;

    }
};


int main()
{
    Solution orj;
    vector<vector<int>> grid={{7,3,4,9},{2,3,6,2},{2,3,7,0}};
    cout<<orj.numberOfPaths(grid,1)<<endl;
    return 0;
}