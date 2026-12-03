#include <fstream>
#include <iostream>
#include <vector>

static size_t implicitMin = 0;
static size_t implicitMax = 0;

bool inMatrix(int val) { return implicitMin <= val && val <= implicitMax; }

int main() {
  std::fstream file("day3/input.txt");
  std::vector<std::vector<char>> matrix;
  std::string line;
  while (file >> line) {
    matrix.push_back(std::vector<char>(line.begin(), line.end()));
  }
  implicitMax = matrix.size() - 1;
  size_t cnt = 0;
  for (int k = 1; k < matrix.size(); ++k) {
    for (int i = 0; i < matrix.size(); ++i) {
      for (int j = 0; j < matrix[0].size(); ++j) {
        for (int d = 0; d < matrix.size(); ++d) {
          if (!(inMatrix(i + k) && inMatrix(j + d) && inMatrix(i + k - d) &&
              inMatrix(j + k + d) && inMatrix(i - d) && inMatrix(j + k))) {
            continue;
          }
          if (matrix[i][j] == '#' && matrix[i + k][j + d] == '#' &&
              matrix[i - d][j + k] == '#' &&
              matrix[i + k - d][j + k + d] == '#') {
            cnt += 1;
          }
        }
      }
    }
  }
  std::cout << cnt << std::endl;
}