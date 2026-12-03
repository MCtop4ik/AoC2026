#include <iostream>
#include <fstream>

int main() {
    std::string pattern = "roygbv";
    std::fstream file("day2/input.txt");
    std::string commands;
    file >> commands;
    size_t ans = 0;
    size_t position = 0;
    for (char command : commands) {
        for (size_t cur_pos = position + 1; cur_pos < pattern.length() * 2; ++cur_pos) {
            size_t adj_pos = cur_pos % pattern.length();
            if (pattern[adj_pos] == command) {
                ans += cur_pos - position;
                position = adj_pos;
                break;
            }
        }
    }
    std::cout << ans << std::endl;
}