#include <bitset>
#include <boost/algorithm/string/classification.hpp>
#include <boost/algorithm/string/split.hpp>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>
#include <sstream>

auto tokenize(const std::string &s,
              const std::string &delim) -> std::vector<std::string> {
  std::vector<std::string> tokens;
  boost::split(tokens, s, boost::is_any_of(delim));
  return tokens;
}

int main() {
  std::ifstream in("day23.txt");
  std::string s;
  std::map<std::string, int> cnt;
  std::map<int, std::string> revcnt;
  std::vector<std::vector<int>> matadj(1000, std::vector<int>(1000));
  std::vector<std::vector<int>> adj(1000, std::vector<int>());
  // std::bitset<600> bits[600];
  std::bitset<20> bits[20];
  std::string example = R"(kh-tc
qp-kh
de-cg
ka-co
yn-aq
qp-ub
cg-tb
vc-aq
tb-ka
wh-tc
yn-cg
kh-ub
ta-co
de-co
tc-td
tb-wq
wh-td
ta-ka
td-qp
aq-cg
wq-ub
ub-vc
de-ta
wq-aq
wq-vc
wh-yn
ka-de
kh-ta
co-tc
wh-qp
tb-vc
td-yn)";
std::stringstream ss(example);
  while (std::getline(ss, s)) {
    auto tmp = tokenize(s, "-");
    if (!cnt.contains(tmp[0])) {
      cnt[tmp[0]] = cnt.size();
      revcnt[cnt[tmp[0]]] = tmp[0];
    }
    if (!cnt.contains(tmp[1])) {
      cnt[tmp[1]] = cnt.size();
      revcnt[cnt[tmp[1]]] = tmp[1];
    }
    matadj[cnt[tmp[0]]][cnt[tmp[1]]] = matadj[cnt[tmp[1]]][cnt[tmp[0]]] = 1;
    bits[cnt[tmp[0]]].set(cnt[tmp[1]]);
    bits[cnt[tmp[1]]].set(cnt[tmp[0]]);
    adj[cnt[tmp[0]]].push_back(cnt[tmp[1]]);
    adj[cnt[tmp[1]]].push_back(cnt[tmp[0]]);
  }
  auto n = cnt.size();
  std::cout << "total nodes: " << n << '\n';
  int res = 0;
  for (size_t i = 0; i < n; ++i) {
    for (size_t j = 0; j < adj[i].size(); ++j) {
      for (size_t k = 0; k < adj[i].size(); ++k) {
        if (j == k) {
          continue;
        }
        int u = adj[i][j];
        int v = adj[i][k];
        if (!revcnt[u].starts_with("t") and !revcnt[v].starts_with("t") and
            !revcnt[i].starts_with("t")) {
          continue;
        }
        if (matadj[i][u] & matadj[i][v] & matadj[u][v]) {
          ++res;
        }
      }
    }
  }
  std::cout << "part 1: " << res / 6 << '\n';
  for (size_t i = 0; i < n; ++i) {
    bits[i].set(i);
  }
  // std::cout << bits[0].to_string() << '\n';
  int cur = 0;
  int candidate = -1;
  for (size_t i = 0; i < n; ++i) {
    bool check = true;
    for (size_t j = 0; j < n; ++j) {
      if (!bits[i][j]) {
        continue;
      }
      if ((bits[i] & bits[j]) != bits[i]) {
        check = false;
        break;
      }
    }
    if (check and bits[i].count() > cur) {
      cur = bits[i].count();
      candidate = i;
    }
  }
  for (size_t i = 0; i < n; ++i) {
    std::cout << bits[i].to_string() << '\n';
  }
  std::cout << cur << ' ' << candidate << ' ' << revcnt[candidate] << '\n';
  return 0;
}