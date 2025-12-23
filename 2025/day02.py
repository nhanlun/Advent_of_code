def check1(x):
    x = str(x)
    if len(x) % 2 != 0:
        return True
    tmp = len(x) // 2
    for i in range(tmp):
        if x[i] != x[tmp + i]:
            return True
    return False


def check2(x):
    x = str(x)
    for i in range(1, len(x) // 2 + 1):
        if len(x) % i == 0:
            tmp = x[:i]
            check = False
            for j in range(1, len(x) // i):
                if tmp != x[j * i : j * i + i]:
                    check = True
                    break
            if not check:
                return check
    return True


def main():
    with open("day02.txt", "r") as f:
        inp = [line.strip() for line in f.readlines()]
    ranges = [r.split("-") for r in inp[0].split(",")]
    ranges = [[int(r[0]), int(r[1])] for r in ranges]
    ranges.sort()
    res = 0
    for r in ranges:
        start = r[0]
        stop = r[1]

        for i in range(start, stop + 1):
            if not check1(i):
                res += i
    print(f"part1: {res}")

    res = 0
    for r in ranges:
        start = r[0]
        stop = r[1]

        for i in range(start, stop + 1):
            if not check2(i):
                res += i
    print(f"part2: {res}")


if __name__ == "__main__":
    main()
