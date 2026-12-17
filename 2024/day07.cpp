#include <boost/algorithm/string.hpp>
#include <boost/tokenizer.hpp>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

auto tokenize(const std::string &s,
              const std::string &delim) -> std::vector<std::string> {
  std::vector<std::string> tokens;
  boost::split(tokens, s, boost::is_any_of(delim));
  return tokens;
}

auto check(int pos, const std::vector<long long> &vals, long long cur,
           long long total) -> bool {
  if (pos >= vals.size()) {
    return cur == total;
  }
  if (cur > total) {
    return false;
  }
  if (check(pos + 1, vals, cur + vals[pos], total)) {
    return true;
  }
  return check(pos + 1, vals, cur * vals[pos], total);
}

void part1(const std::vector<std::pair<std::string, std::string>> &inputs) {
  long long sum = 0;
  for (const auto &inp : inputs) {
    auto total = std::stoll(inp.second);
    auto tokens = tokenize(inp.first, " ");
    std::vector<long long> vals;
    for (const auto &token : tokens) {
      if (token.empty()) {
        continue;
      }
      vals.push_back(std::stoll(token));
    }
    if (check(1, vals, vals[0], total)) {
      std::cout << inp.first << ": " << inp.second << '\n';
      sum += total;
    }
  }
  std::cout << "part 1: " << sum << '\n';
}

int main() {
  std::ifstream in("day07.txt");
  std::string s;
  std::vector<std::pair<std::string, std::string>> inputs;
  while (std::getline(in, s)) {
    auto tmp = tokenize(s, ":");
    inputs.emplace_back(tmp[1], tmp[0]);
  }
  part1(inputs);
}