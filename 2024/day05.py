with open("day05.txt", "r") as f:
    lines = [line.strip() for line in f.readlines()]

rules = {}

for i in range(len(lines)):
    if lines[i] == "":
        lines = lines[i + 1 :]
        break

    tokens = lines[i].split("|")
    if tokens[0] not in rules:
        rules[tokens[0]] = []
    rules[tokens[0]].append(tokens[1])


def calc(line):
    tokens = line.split(",")
    for i in range(len(tokens)):
        for j in range(i + 1, len(tokens)):
            if tokens[j] in rules and tokens[i] in rules[tokens[j]]:
                return -1
    return int(tokens[len(tokens) // 2])


res = 0
for line in lines:
    tmp = calc(line)
    if tmp > 0:
        res += tmp

print("part 1:", res)


def calc2(line):
    tokens = line.split(",")
    for i in range(len(tokens)):
        for j in range(i + 1, len(tokens)):
            if tokens[j] in rules and tokens[i] in rules[tokens[j]]:
                tokens[j], tokens[i] = tokens[i], tokens[j]
    return int(tokens[len(tokens) // 2])


res = 0
for line in lines:
    if calc(line) < 0:
        res += calc2(line)
print("part 2:", res)
