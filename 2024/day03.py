import re

with open("day03.txt", 'r') as f:
    lines = f.readlines()

res = 0
for line in lines:
    muls = re.findall("mul\(\d{1,3},\d{1,3}\)", line)
    for mul in muls:
        nums = re.findall("\d{1,3}", mul)
        res += int(nums[0]) * int(nums[1])

print('part 1:', res)

enabled = True

res = 0
master = ''
for line in lines:
    master += line

segments = master.split("do()")
for segment in segments:
    segments2 = segment.split("don't()")
    muls = re.findall("mul\(\d{1,3},\d{1,3}\)", segments2[0])
    for mul in muls:
        nums = re.findall("\d{1,3}", mul)
        res += int(nums[0]) * int(nums[1])

print('part 2:', res)