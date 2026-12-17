import copy

with open("day06.txt", "r") as f:
    lines = [line.strip() for line in f.readlines()]

m = len(lines)
n = len(lines[0])


def getStart():
    for i in range(m):
        for j in range(n):
            if lines[i][j] == "^":
                return (i, j)


start = getStart()

rr = [-1, 0, 1, 0]
cc = [0, 1, 0, -1]

cur = 0
result = [['.' for _ in range(n)] for _ in range(m)]


def inside(pos):
    return pos[0] >= 0 and pos[0] < m and pos[1] >= 0 and pos[1] < n


result[start[0]][start[1]] = "X"


def gogo():
    global start
    global cur
    while True:
        pre = start
        start = (start[0] + rr[cur], start[1] + cc[cur])
        if not inside(start):
            return
        if lines[start[0]][start[1]] == '#':
            start = pre
            cur = (cur + 1) % 4
            continue
        result[start[0]][start[1]] = 'X'


gogo()

res = 0
for l in result:
    res += l.count("X")
print("part 1:", res)
