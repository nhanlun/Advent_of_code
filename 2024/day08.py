with open("day08.txt", "r") as f:
    lines = [line.strip() for line in f.readlines()]

pos = {}

for i in range(len(lines)):
    for j in range(len(lines[i])):
        if lines[i][j] != ".":
            if lines[i][j] not in pos:
                pos[lines[i][j]] = []
            pos[lines[i][j]].append((i, j))

result = [["." for _ in range(len(lines[0]))] for _ in range(len(lines))]


def inside(x, y):
    return x >= 0 and y >= 0 and x < len(lines) and y < len(lines[0])


for key in pos.keys():
    for i in range(len(pos[key])):
        for j in range(i + 1, len(pos[key])):
            u1, v1 = pos[key][i]
            u2, v2 = pos[key][j]

            vec1 = u2 - u1
            vec2 = v2 - v1

            uu = u2 + vec1
            vv = v2 + vec2

            if inside(uu, vv):
                result[uu][vv] = "#"

            uu = u1 - vec1
            vv = v1 - vec2

            if inside(uu, vv):
                result[uu][vv] = "#"

res = 0
for i in range(len(lines)):
    res += result[i].count("#")
print("part 1:", res)

result = [["." for _ in range(len(lines[0]))] for _ in range(len(lines))]
for key in pos.keys():
    for i in range(len(pos[key])):
        for j in range(i + 1, len(pos[key])):
            u1, v1 = pos[key][i]
            u2, v2 = pos[key][j]

            vec1 = u2 - u1
            vec2 = v2 - v1

            uu, vv = u2, v2
            while True:
                uu += vec1
                vv += vec2

                if inside(uu, vv):
                    result[uu][vv] = "#"
                else:
                    break

            uu, vv = u1, v1
            while True:
                uu -= vec1
                vv -= vec2

                if inside(uu, vv):
                    result[uu][vv] = "#"
                else:
                    break
            result[u1][v1] = "#"
            result[u2][v2] = "#"
res = 0
for i in range(len(lines)):
    res += result[i].count("#")
print("part 2:", res)
