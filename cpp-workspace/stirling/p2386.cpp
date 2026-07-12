 #include<bits/stdc++.h>
 //#define sc(x) scanf("%lld",%x)
 typedef long long ll;
 #define mn 30
 using namespace std;
 ll dp[mn][mn],x,y,z; 
 int main()
 {
    dp[0][0]=1;
    //for(int i=0;i<mn;i++)
      //  dp[1][i]=dp[i][0]=1;
    for(int i=1;i<mn;i++)
        for(int j=0;j<mn;j++)
        {
            if(j<i)
            {
                dp[i][j]=dp[i-1][j];
            }else{
                dp[i][j]=dp[i-1][j]+dp[i][j-i];
            }
        }
                

    for(cin>>x;x--;) 
    {
        cin>>y>>z;
        cout<<dp[z][y]<<endl;
    }
    return 0;
 }