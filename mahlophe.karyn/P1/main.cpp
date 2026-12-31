#include <iostream>
#include <cstddef>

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
  size_t sumDup = 0;
  size_t incSeq = 0;

  int prev1 = 0;
  int prev2 = 0;
  int x = 0;

  while (true)
  {
    if (!(std::cin >> x))
    {
      std::cerr << "Error: input is not a sequence\n";
      return mahlophe::EXIT_INPUT_ERROR;
    }

    if (x == 0)
    {
      break;
    }

    if (count >= 1 && mahlophe::isIncreasing(x, prev1))
    {
      ++incSeq;
    }

    if (count >= 2 && mahlophe::isSumOfPrevious(x, prev1, prev2))
    {
      ++sumDup;
    }

    prev2 = prev1;
    prev1 = x;
    ++count;
  }

  if (count < 3)
  {
    std::cerr << "Error: sequence is too short for SUM-DUP\n";
    std::cout << incSeq << "\n";
    return mahlophe::EXIT_SHORT_SEQ;
  }

  std::cout << sumDup << "\n";
  std::cout << incSeq << "\n";

  return mahlophe::EXIT_OK;
}
