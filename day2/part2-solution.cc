#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

int main() {
  std::fstream file("day2/input.txt");
  std::string commands;
  file >> commands;
  std::unordered_map<char, size_t> cnts;
  for (char c : commands) {
    cnts[c] += 1;
  }
  std::cout << std::string(cnts['r'], 'r') << std::string(cnts['v'], 'v')
            << std::string(cnts['b'], 'b') << std::string(cnts['g'], 'g')
            << std::string(cnts['y'], 'y') << std::string(cnts['o'], 'o')
            << std::endl;
  // put this string in input to get distance
}