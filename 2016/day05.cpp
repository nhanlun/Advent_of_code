#include <iostream>
#include <openssl/md5.h>
#include <optional>
#include <vector>

constexpr auto inpString = "abbhdwsy";
// constexpr auto inpString = "abc";

int main() {
  int curId = 0;
  auto check = [](const std::string &s) {
    for (int i = 0; i < 5; ++i) {
      if (s[i] != '0') {
        return false;
      }
    }
    return true;
  };
  auto convertToHex = [](const unsigned char *s) {
    char buf[32];
    for (int i = 0; i < 16; ++i) {
      sprintf(buf + 2 * i, "%.2x", s[i]);
    }
    return std::string(buf);
  };

  std::cout << "part 1: ";
  for (int i = 0; i < 8; ++i) {
    while (true) {
      auto tmp = inpString + std::to_string(curId);
      unsigned char md5Result[16];
      MD5((unsigned char *)tmp.c_str(), tmp.size(), md5Result);
      auto hex = convertToHex(md5Result);
      ++curId;
      if (check(hex)) {
        std::cout << hex[5]; 
        break;
      }
    }
  }
  std::cout << '\n';

  std::cout << "part 2: ";
  curId = 0;
  std::vector<std::optional<char>> result(8);
  for (int i = 0; i < 8; ++i) {
    while (true) {
      auto tmp = inpString + std::to_string(curId);
      unsigned char md5Result[16];
      MD5((unsigned char *)tmp.c_str(), tmp.size(), md5Result);
      auto hex = convertToHex(md5Result);
      ++curId;
      if (check(hex) && hex[5] >= '0' && hex[5] <= '7') {
        int pos = hex[5] - '0';
        // std::cout << curId << ' ' << hex << '\n';
        if (!result[pos].has_value()) {
          result[pos] = hex[6];
          break;
        }
      }
    }
  }
  for (int i = 0; i < 8; ++i) {
    std::cout << result[i].value();
  }
  std::cout << '\n';
  return 0;
}