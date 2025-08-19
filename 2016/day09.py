import sys


def main() -> None:
    if len(sys.argv) > 1:
        with open(sys.argv[1], "r") as f:
            data = f.readlines()[0].strip()
    else:
        data = input()

    i = 0
    total_len1 = 0
    print(len(data))

    while i < len(data):
        if data[i] == "(":
            j = i + 1
            while data[j] != "x":
                j += 1
            length = int(data[i + 1 : j])

            k = j + 1
            while data[k] != ")":
                k += 1
            repeat = int(data[j + 1 : k])

            total_len1 += length * repeat
            i = k + 1 + length
        else:
            total_len1 += 1
            i += 1

    print(total_len1)

    i = len(data) - 1
    while i > 0:



if __name__ == "__main__":
    main()
