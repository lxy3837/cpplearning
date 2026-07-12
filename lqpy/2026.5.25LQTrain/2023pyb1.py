ans = ['2', '0', '2', '3']
num = 0
ptr = 0
for i in range(12345678, 98765433):
    j = str(i)
    ptr = 0
    for _ in j:
        if _ == ans[ptr]:
            ptr += 1
        if ptr==4:
            break
    if ptr != 4:
        num += 1
    print(num,i)
print(num)
