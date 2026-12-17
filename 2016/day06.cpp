#include <fstream>
#include <iostream>
#include <map>
#include <vector>

int main() {
  std::ifstream in("day06.txt");
  std::string s;

  std::vector<std::string> a;
  while (in >> s) {
    a.push_back(s);
  }

  std::map<char, int> cnt[10];

  for (const auto &str : a) {
    for (size_t i = 0; i < str.size(); ++i) {
      cnt[i][str[i]]++;
    }
  }

  std::cout << "part 1: ";
  for (size_t i = 0; i < a[0].size() and not cnt[i].empty(); ++i) {
    int Max = 0;
    char res = ' ';
    for (auto &item : cnt[i]) {
      if (item.second > Max) {
        Max = item.second;
        res = item.first;
      }
    }
    std::cout << res;
  }
  std::cout << '\n';
  std::cout << "part 2: ";
  for (size_t i = 0; i < a[0].size() and not cnt[i].empty(); ++i) {
    int Min = 1e9;
    char res = ' ';
    for (auto &item : cnt[i]) {
      if (item.second < Min) {
        Min = item.second;
        res = item.first;
      }
    }
    std::cout << res;
  }
  return 0;
}