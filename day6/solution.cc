#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

std::pair<int64_t, std::vector<int64_t>> parseLine(std::string input) {
  auto dash_pos = input.find('-');
  int64_t first = std::stoll(input.substr(0, dash_pos));
  std::string tail_str = input.substr(dash_pos + 1);

  std::vector<int64_t> tail;
  std::stringstream ss(tail_str);
  std::string item;
  while (std::getline(ss, item, ',')) {
    tail.push_back(std::stoll(item));
  }
  return {first, tail};
}

int ecc(int64_t vertex, std::vector<std::vector<int64_t>> &graph) {
  std::queue<std::pair<int64_t, int>> q;
  std::vector<int32_t> was(4000, 0);
  q.push({vertex, 0});
  int max_d = 0;
  while (!q.empty()) {
    auto cur_p = q.front();
    auto cur_v = cur_p.first;
    auto dist = cur_p.second;
    max_d = std::max(max_d, dist);
    q.pop();
    was[cur_v] = true;
    for (auto v : graph[cur_v]) {
      if (!was[v]) {
        was[v] = true;
        q.push({v, dist + 1});
      }
    }
  }
  return max_d;
}

int main() {
  std::fstream file("day6/input.txt");
  std::string line;
  std::vector<std::vector<int64_t>> graph(4000);
  std::vector<int> exists(4000, false);
  while (file >> line) {
    auto parsed = parseLine(line);
    int64_t u = parsed.first;
    exists[u] = true;
    for (auto v : parsed.second) {
      graph[u].push_back(v);
      exists[v] = true;
      graph[v].push_back(u);
    }
  }
  std::vector<int64_t> eccs;
  std::vector<int64_t> ids;
  for (int i = 0; i < (int)graph.size(); ++i) {
    if (exists[i]) {
      eccs.push_back(ecc(i, graph));
      ids.push_back(i);
    }
  }
  auto min_it = std::min_element(eccs.begin(), eccs.end());
  int pos = std::distance(eccs.begin(), min_it);
  std::cout << "Min ecc " << *min_it << " vertex " << ids[pos] << "\n";
}