#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

auto check(const std::string &line) -> bool {
  std::stringstream ss(line);
  int level;
  int prev = -1;
  int cmp = 0;
  while (ss >> level) {
    if (prev == -1) {
      prev = level;
      continue;
    }
    if (abs(level - prev) > 3) {
      return false;
    }
    if (level > prev) {
      if (cmp == -1) {
        return false;
      }
      cmp = 1;
    } else if (level < prev) {
      if (cmp == 1) {
        return false;
      }
      cmp = -1;
    } else {
      return false;
    }
    prev = level;
  }
  return true;
}

auto check2(const std::string &line) -> bool {
  if (check(line)) {
    return true;
  }
  std::stringstream ss(line);
  std::vector<int> a;
  int level;
  while (ss >> level) {
    a.push_back(level);
  }
  for (size_t chosen = 0; chosen < a.size(); chosen++) {
    std::vector<int> b;
    for (size_t i = 0; i < a.size(); ++i) {
      if (i == chosen) {
        continue;
      }
      b.push_back(a[i]);
    }

    bool res = true;
    for (size_t i = 1; i < b.size(); ++i) {
      if (b[i] <= b[i - 1]) {
        res = false;
        break;
      }
      if (abs(b[i] - b[i - 1]) > 3) {
        res = false;
        break;
      }
    }

    if (res) {
      return true;
    }

    res = true;

    for (size_t i = 1; i < b.size(); ++i) {
      if (b[i] >= b[i - 1]) {
        res = false;
        break;
      }
      if (abs(b[i] - b[i - 1]) > 3) {
        res = false;
        break;
      }
    }

    if (res) {
      return true;
    }
  }
  return false;
}

int main() {
  std::ifstream in("../day02.txt");
  std::string line;
  int res = 0;
  while (std::getline(in, line)) {
    res += check2(line);
  }
  // std::cout << "part 1: " << res << '\n';
  std::cout << "part 2: " << res << '\n';
}