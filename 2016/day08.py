#!/usr/bin/env python3
# Writen by gpt-oss-20b
import sys
import re

WIDTH, HEIGHT = 50, 6  # 50 columns (x), 6 rows (y)
screen = [[False] * WIDTH for _ in range(HEIGHT)]  # False == off, True == on


def rect(a: int, b: int) -> None:
    """Turn on a rectangle of width a and height b at the top‑left."""
    for y in range(b):
        for x in range(a):
            screen[y][x] = True


def rotate_row(y: int, shift: int) -> None:
    """Shift row y to the right by `shift` pixels (wrap around)."""
    shift %= WIDTH
    if shift == 0:
        return
    # slice‑copy trick – works in O(WIDTH)
    screen[y] = screen[y][-shift:] + screen[y][:-shift]


def rotate_col(x: int, shift: int) -> None:
    """Shift column x down by `shift` pixels (wrap around)."""
    shift %= HEIGHT
    if shift == 0:
        return
    # extract the column, rotate it, write back
    col = [screen[y][x] for y in range(HEIGHT)]
    rotated = col[-shift:] + col[:-shift]
    for y in range(HEIGHT):
        screen[y][x] = rotated[y]


def parse_and_execute(line: str) -> None:
    """Parse a single instruction line and execute it."""
    if line.startswith("rect"):
        m = re.match(r"rect (\d+)x(\d+)", line)
        a, b = map(int, m.groups())
        rect(a, b)

    elif line.startswith("rotate row"):
        # rotate row y=A by B
        m = re.match(r"rotate row y=(\d+) by (\d+)", line)
        y, shift = map(int, m.groups())
        rotate_row(y, shift)

    elif line.startswith("rotate column"):
        # rotate column x=A by B
        m = re.match(r"rotate column x=(\d+) by (\d+)", line)
        x, shift = map(int, m.groups())
        rotate_col(x, shift)

    else:
        raise ValueError(f"Unknown instruction: {line!r}")


def main() -> None:
    # read all lines from stdin or a file passed as first argument
    if len(sys.argv) > 1:
        with open(sys.argv[1], "r") as f:
            lines = [ln.strip() for ln in f if ln.strip()]
    else:
        lines = [ln.strip() for ln in sys.stdin if ln.strip()]

    # execute each instruction
    for line in lines:
        parse_and_execute(line)

    # count lit pixels
    lit = sum(cell for row in screen for cell in row)
    print(lit)
    for y in range(len(screen)):
        line = ''.join('#' if screen[y][x] else '.' for x in range(len(screen[y])))
        print(line)


if __name__ == "__main__":
    main()
