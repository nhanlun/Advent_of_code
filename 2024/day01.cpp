#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

int main() {
  std::ifstream in("day01.txt");
  int x, y;
  std::vector<int> a1, a2;
  while (in >> x >> y) {
    a1.emplace_back(x);
    a2.emplace_back(y);
  }

  std::sort(a1.begin(), a1.end());
  std::sort(a2.begin(), a2.end());
  int res = 0;
  for (size_t i = 0; i < a1.size(); ++i) {
    res += abs(a1[i] - a2[i]);
  }
  std::cout << "part 1: " << res << '\n';

  std::map<int, int> cnt;
  for (auto i : a2) {
    cnt[i]++;
  }
  res = 0;
  for (auto i : a1) {
    res += i * cnt[i];
  }
  std::cout << "part 2: " << res << '\n';

  return 0;
}