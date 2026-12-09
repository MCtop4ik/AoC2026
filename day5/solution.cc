#include <cstdint>
#include <iostream>
#include <memory>
#include <set>
#include <vector>

template <typename T> struct ICommand {
  virtual ~ICommand<T>() = default;
  virtual T execute(int64_t current_value) = 0;
};

// [A]: When pressed, appends A to the displayed value.
class AppendCommand final : public ICommand<int64_t> {
public:
  AppendCommand(int64_t value) : value_(value) {}

  int64_t execute(int64_t current_value) override {
    return current_value * 10 + value_;
  }

private:
  int64_t value_;
};

// [*A]: When pressed, multiplies the displayed value by A.
class MultiplyCommand final : public ICommand<int64_t> {
public:
  MultiplyCommand(int64_t value) : value_(value) {}

  int64_t execute(int64_t current_value) override {
    return current_value * value_;
  }

private:
  int64_t value_;
};

// [/A]: When pressed, divides the displayed value by A, rounded down.
class DivisionCommand final : public ICommand<int64_t> {
public:
  DivisionCommand(int64_t value) : value_(value) {}

  int64_t execute(int64_t current_value) override {
    return current_value / value_;
  }

private:
  int64_t value_;
};

// [A->B]: When pressed, replaces all instances of A
// in the displayed value with B.
class ReplaceCommand final : public ICommand<int64_t> {
public:
  ReplaceCommand(int64_t a, int64_t b) : a_(a), b_(b) {}

  int64_t execute(int64_t current_value) override {
    if (current_value == 0) {
      return (a_ == 0) ? b_ : 0;
    }
    return replace(current_value);
  }

private:
  int64_t replace(int64_t num, int64_t store_num = 0, int64_t place = 1) {
    if (num == 0)
      return store_num;
    int64_t digit = (num % 10 == a_) ? b_ : (num % 10);
    return replace(num / 10, store_num + digit * place, place * 10);
  }

private:
  int64_t a_;
  int64_t b_;
};

// [oct]: When pressed, replaces the displayed value with the digits of its
// octal representation.
class OctCommand final : public ICommand<int64_t> {
public:
  int64_t execute(int64_t current_value) override {
    return to_oct(current_value);
  }

private:
  int64_t to_oct(int64_t num, int64_t store_num = 0, int64_t place = 1) {
    if (num == 0)
      return store_num;
    return to_oct(num / 8, store_num + (num % 8) * place, place * 10);
  }
};

// [bksp]: When pressed, removes the rightmost digit of the displayed value.
class BkspCommand final : public ICommand<int64_t> {
public:
  int64_t execute(int64_t current_value) override { return current_value / 10; }
};

std::set<int64_t>
countUnique(int val, std::set<int64_t> vals, int depth,
            std::vector<std::unique_ptr<ICommand<int64_t>>> &commands) {
  vals.insert(val);
  if (depth == 0) {
    return vals;
  }
  std::set<int64_t> tmp;
  for (auto &c : commands) {
    tmp.merge(countUnique(c->execute(val), vals, depth - 1, commands));
  }
  tmp.merge(vals);
  return tmp;
}

int main() {
  // [oct] [1->9] [*9] [*5] [/3] [6] [bksp] [9] [0->2]
  std::vector<std::unique_ptr<ICommand<int64_t>>> commands;
  commands.reserve(9);

  commands.push_back(std::make_unique<OctCommand>());
  commands.push_back(std::make_unique<ReplaceCommand>(1, 9));
  commands.push_back(std::make_unique<MultiplyCommand>(9));
  commands.push_back(std::make_unique<MultiplyCommand>(5));
  commands.push_back(std::make_unique<DivisionCommand>(3));
  commands.push_back(std::make_unique<AppendCommand>(6));
  commands.push_back(std::make_unique<BkspCommand>());
  commands.push_back(std::make_unique<AppendCommand>(9));
  commands.push_back(std::make_unique<ReplaceCommand>(0, 2));

  auto vals = countUnique(0, {0}, 3, commands);
  int sum = 0;
  for (auto val : vals) {
    sum += val;
  }
  std::cout << sum << std::endl;
}
