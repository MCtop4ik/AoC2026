#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

int process(std::string str) {
  std::unordered_map<char, int> mapper;
  mapper['r'] = 0b000001;
  mapper['o'] = 0b000010;
  mapper['y'] = 0b000100;
  mapper['g'] = 0b001000;
  mapper['b'] = 0b010000;
  mapper['v'] = 0b100000;
  mapper['?'] = 0b111111;
  std::vector<int> word;
  for (char ch : str) {
    word.push_back(mapper[ch]);
  }
  for (int i = 1; i <= word.size(); ++i) {
    std::vector<int> subword = word;
    subword.resize(i);
    bool is_good = true;
    for (int j = 0; j < word.size(); ++j) {
      if ((word[j] & subword[j % i]) == 0) {
        is_good = false;
      } else {
        if (subword[j % i] == mapper['?']) {
          subword[j % i] = word[j];
        }
      }
    }
    if (is_good) {
      return subword.size();
    }
  }
  return -1;
}

int main() {
  std::fstream file("day4/input.txt");
  std::string line;
  std::string full_line;
  while (file >> line) {
      full_line += line;
  }
  std::cout << process(full_line) << std::endl;
}