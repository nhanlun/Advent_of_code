def part1(inp):
    cur = 50
    res = 0
    for cmd in inp:
        direction = cmd[0]
        step = int(cmd[1:])

        if direction == "L":
            cur = cur - (step % 100)
            if cur < 0:
                cur += 100
        else:
            cur = (cur + step) % 100

        if cur == 0:
            res += 1
    print(f"part1: {res}")


def part2(inp):
    cur = 50
    res = 0
    for cmd in inp:
        direction = cmd[0]
        step = int(cmd[1:])

        if direction == "L":
            for i in range(step):
                cur -= 1
                if cur == 0:
                    res += 1
                elif cur < 0:
                    cur += 100
        else:
            cur += step
            while cur >= 100:
                cur -= 100
                res += 1

    print(f"part2: {res}")


def main():
    with open("day01.txt", "r") as f:
        inp = f.readlines()
    inp = [line.strip() for line in inp]
    part1(inp)
    part2(['L150'])


if __name__ == "__main__":
    main()
