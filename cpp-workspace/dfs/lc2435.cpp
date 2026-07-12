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
    int numberOfPaths(vector<vector<int>>& grid, int k) {    
        r=k;
        ans = 0;
        x = 0;
        y = 0;
        add = 0;
        def(grid);
        return ans;
    }

    void def(vector<vector<int>>& grid)
    {

        int m=grid[0].size()-1;
        int n=grid.size()-1;
        add+=grid[x][y];

        if(x==n&&y==m)
        {
            if(add%r==0) ans=(ans+1) % MOD;
            add-=grid[x][y];
            return;
        }
        if(y<m)
        {
            y++;
            def(grid);
            y--;
        }
        if(x<n)
        {
            x++;
            def(grid);            
            x--;
        }
        
        add-=grid[x][y];

    }
};


int main()
{
    Solution orj;
    vector<vector<int>> grid={{7,3,4,9},{2,3,6,2},{2,3,7,0}};
    cout<<orj.numberOfPaths(grid,1)<<endl;
    return 0;
}