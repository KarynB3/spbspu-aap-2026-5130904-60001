#include <cstddef>
#include <iostream>

namespace mahlophe
{
  constexpr int EXIT_OK = 0;
  constexpr int EXIT_INPUT_ERROR = 1;
  constexpr int EXIT_SHORT_SEQ = 2;

  bool isIncreasing(int current, int prev)
  {
    return current > prev;
  }

  bool isSumOfPrevious(int current, int prev1, int prev2)
  {
    return static_cast< long long >(current) == static_cast< long long >(prev1) + prev2;
  }
}

int main()
{
  size_t count = 0;
  size_t sum_dup = 0;
  size_t inc_seq = 0;

  int prev1 = 0;
  int prev2 = 0;
  int x = 0;

  while (std::cin >> x)
  {
    if (x == 0)
    {
      break;
    }

    if (count >= 1 && mahlophe::isIncreasing(x, prev1))
    {
      ++inc_seq;
    }

    if (count >= 2 && mahlophe::isSumOfPrevious(x, prev1, prev2))
    {
      ++sum_dup;
    }

    prev2 = prev1;
    prev1 = x;
    ++count;
  }

  if (!std::cin)
  {
    std::cerr << "Error: input is not a sequence\n";
    return mahlophe::EXIT_INPUT_ERROR;
  }

  if (count < 3)
  {
    std::cerr << "Error: sequence is too short for SUM-DUP\n";
    std::cout << inc_seq << "\n";
    return mahlophe::EXIT_SHORT_SEQ;
  }

  std::cout << sum_dup << "\n";
  std::cout << inc_seq << "\n";

  return mahlophe::EXIT_OK;
}
