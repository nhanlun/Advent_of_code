#include <fstream>
#include <iostream>
#include <vector>

int main() {
  std::ifstream in("day04.txt");
  std::vector<std::string> a;
  std::string s;
  while (in >> s) {
    a.push_back(s);
  }
  int rr[] = {0, 0, 1, -1, 1, -1, -1, 1};
  int cc[] = {1, -1, 0, 0, -1, -1, 1, 1};
  auto inside = [&](int x, int y) {
    return x >= 0 && y >= 0 && x < (int)a.size() && y < (int)a[0].size();
  };
  int res = 0;
  for (size_t i = 0; i < a.size(); ++i) {
    for (size_t j = 0; j < a[0].size(); ++j) {
      for (int dir = 0; dir < 8; ++dir) {
        std::string cur;
        for (int k = 0; k < 4; ++k) {
          int u = i + rr[dir] * k;
          int v = j + cc[dir] * k;
          if (!inside(u, v)) {
            break;
          }
          cur += a[u][v];
        }
        res += cur == "XMAS";
      }
    }
  }
  std::cout << "part 1: " << res << '\n';

  res = 0;
  for (size_t i = 1; i + 1 < a.size(); ++i) {
    for (size_t j = 1; j + 1 < a[0].size(); ++j) {
      if (a[i][j] != 'A') {
        continue;
      }
      int cnt1 = 0;
      int cnt2 = 0;
      cnt1 += a[i - 1][j - 1] == 'M';
      cnt1 += a[i + 1][j + 1] == 'S';
      cnt1 -= a[i - 1][j - 1] == 'S';
      cnt1 -= a[i + 1][j + 1] == 'M';
      if (cnt1 != -2 && cnt1 != 2) {
        continue;
      }
      cnt2 += a[i - 1][j + 1] == 'M';
      cnt2 += a[i + 1][j - 1] == 'S';
      cnt2 -= a[i - 1][j + 1] == 'S';
      cnt2 -= a[i + 1][j - 1] == 'M';
      res += (cnt2 == -2) || (cnt2 == 2); 
    }
  }
  std::cout << "part 2: " << res << '\n';
  return 0;
}