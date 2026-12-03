#include <fstream>
#include <iostream>
#include <vector>

int main() {
  std::fstream file("day3/input.txt");
  std::vector<std::vector<char>> matrix;
  std::string line;
  while (file >> line) {
    matrix.push_back(std::vector<char>(line.begin(), line.end()));
  }
  size_t cnt = 0;
  for (int k = 1; k < matrix.size(); ++k) {
    for (int i = 0; i < matrix.size() - k; ++i) {
      for (int j = 0; j < matrix[0].size() - k; ++j) {
        if (matrix[i][j] == '#' && matrix[i + k][j] == '#' &&
            matrix[i][j + k] == '#' && matrix[i + k][j + k] == '#') {
          cnt += 1;
        }
      }
    }
  }
  std::cout << cnt << std::endl;
}