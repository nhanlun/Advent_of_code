#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/split.hpp>
#include <fstream>
#include <iostream>
#include <numeric>
#include <vector>

auto tokenize(const std::string &s,
              const std::string &delim = " ") -> std::vector<std::string> {
  std::vector<std::string> tokens;
  boost::split(tokens, s, boost::is_any_of(delim));
  return tokens;
}

void part1(const std::vector<std::string> &inp) {
  int res = 0;
  for (auto &s : inp) {
    auto tokens = tokenize(s, "-");
    std::vector<int> cnt(255);
    for (size_t i = 0; i + 1 < tokens.size(); ++i) {
      for (auto c : tokens[i]) {
        cnt[c]++;
      }
    }
    std::vector<int> id(255);
    std::iota(id.begin(), id.end(), 0);
    std::sort(id.begin(), id.end(), [&cnt](int x, int y) {
      return (cnt[x] > cnt[y]) || (cnt[x] == cnt[y] && x < y);
    });
    auto tokens2 = tokenize(tokens.back(), "[");
    tokens2.back().pop_back();
    auto sum = std::stoi(tokens2[0]);
    auto check = [&id, &tokens2]() {
      for (int i = 0; i < 5; ++i) {
        if (id[i] != tokens2.back()[i]) {
          return false;
        }
      }
      return true;
    };
    if (check()) {
      res += sum;
    }
  }
  std::cout << "part 1: " << res << '\n';
}

void part2(const std::vector<std::string> &inp) {
  for (auto &s : inp) {
    auto substr = s.substr(0, s.size() - 7);
    auto tokens = tokenize(substr, "-");
    auto times = std::stoi(tokens.back());
    std::string res;
    for (size_t i = 0; i + 1 < tokens.size(); ++i) {
      for (char c : tokens[i]) {
        res.push_back((c - 'a' + times % 26) % 26 + 'a');
      }
      if (times % 2) {
        res.push_back('-');
      } else {
        res.push_back(' ');
      }
    }
    if (res == "northpole object storage ") {
      std::cout << "part 2: " << res << ' ' << times << '\n';
      return;
    }
  }
}

int main() {
  std::ifstream in("../day04.txt");
  std::string s;
  std::vector<std::string> inp;
  while (std::getline(in, s)) {
    inp.push_back(std::move(s));
  }
  part1(inp);
  part2(inp);
  return 0;
}
