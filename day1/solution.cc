#include <algorithm>
#include <cstring>
#include <fstream>
#include <functional>
#include <iostream>
#include <numeric>
#include <unordered_map>
#include <vector>

// argv[1] - filename, argv[2] - part
int main(int argc, char *argv[]) {
  std::fstream file(argv[1]);
  std::unordered_map<size_t, size_t> cnts;
  size_t a;
  while (file.good()) {
    file >> a;
    cnts[a] += 1;
  }

  std::vector<std::pair<size_t, size_t>> v(cnts.begin(), cnts.end());
  if (std::strcmp(argv[2], "part1") == 0) {
    std::sort(v.begin(), v.end(),
              [](const auto &a, const auto &b) { return a.second < b.second; });
  }
  if (std::strcmp(argv[2], "part2") == 0) {
    std::sort(v.begin(), v.end(),
              [](const auto &a, const auto &b) { return a.second > b.second; });
  }

  int topk = 3;
  int top_cur = 0;
  std::vector<size_t> for_ans;
  for (auto it = v.rbegin(); it != v.rend(); ++it) {
    if (top_cur == topk) {
      break;
    }
    for_ans.push_back((*it).first);
    ++top_cur;
  }
  std::cout << std::reduce(for_ans.begin(), for_ans.end(), 1,
                           std::multiplies<size_t>()) << std::endl;
}