
with open("day07.txt", 'r') as f:
    lines = f.readlines()

def check(s):

    def containPalin(ss):
        print(ss)
        for i in range(len(ss)):
            if i + 3 >= len(ss):
                break
            if ss[i] == ss[i + 3] and ss[i + 1] == ss[i + 2] and ss[i] != ss[i + 1]:
                return True
        return False
    
    res = False

    print('#################', s)
    while True:
        pos = s.find('[')
        if pos != -1:
            tmp = s[:pos]
            s = [(pos + 1):]
    return res

res = 0
# lines = [
#     'jaqooeoutgqdpyryfk[tzxibeirtmsivwnhp]pqzckbydavvlwtqlfjw',
# 'kqzzfeoptvzsjud[qgmydefzsujkcffws]kaxikfqxsmcnktxcrim[rzggrvnwlauxruqq]opkibncdbuzxiiwr'
# ]
for line in lines:
    if check(line):
        res += 1
print('part 1:', res)
# print(check('abcd[bddb]xyyx'))
print(check('iubnysibicvduyyr[exauddwzmrbibqlf]ytbvtezgbxjirddstz'))