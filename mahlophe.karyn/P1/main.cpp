#include <iostream>
#include <cstddef>

namespace mahlophe {
  bool analyze(std::istream & in, std::size_t & count, std::size_t & sum_dup, std::size_t & inc_seq)
  {
    int prev1 = 0;
    int prev2 = 0;
    int x = 0;
    while (in >> x) {
      if (x == 0) {
        return true;
      }
      if (count >= 1 && x > prev1) {
        ++inc_seq;
      }
      if (count >= 2 && static_cast< long long >(x) == static_cast< long long >(prev1) + prev2) {
        ++sum_dup;
      }
      prev2 = prev1;
      prev1 = x;
      ++count;
    }
    return false;
  }
}

int main()
{
  std::size_t count = 0;
  std::size_t sum_dup = 0;
  std::size_t inc_seq = 0;
  if (!mahlophe::analyze(std::cin, count, sum_dup, inc_seq)) {
    std::cerr << "Error: input is not a sequence\n";
    return 1;
  }
  int result = 0;
  if (count < 3) {
    std::cerr << "Error: sequence is too short for SUM-DUP\n";
    result = 2;
  } else {
    std::cout << sum_dup << "\n";
  }
  std::cout << inc_seq << "\n";
  return result;
}
