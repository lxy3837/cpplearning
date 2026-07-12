a = input()
s = [[1] for _ in range(26)]
ans = 0
mp={}
for _ in range(len(a)):
    s[ord(a[_])-ord("a")].append(_)
for _ in range(25,-1,-1):
    for i in range(0,len(s[_])):
        if i == 1 and mp.get(s[_][i]-1,0)==0 and mp.get(s[_][i]+1,0)==0:
            mp[s[_][i]]=1
            ans+=_+1
        elif s[_][i]-s[_][i-1]>=2 and mp.get(s[_][i]-1,0)==0 and mp.get(s[_][i]+1,0)==0:
            ans+=_+1
            mp[s[_][i]]=1
            print(ans)
print(ans)



