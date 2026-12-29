#include <iostream>

int main()
{
  int prev = 0, cur = 0, far = 0;
  int loc_min = 0;
  int grt_lss = 0;

  while (std::cin >> far && far != 0) {
    if (prev == 0) {
      prev = far;
      continue;
    }
    if (cur == 0) {
      cur = far;
      continue;
    }

    if (cur < prev && cur < far) {
      loc_min++;
    }
    if (cur < prev && cur > far) {
      grt_lss++;
    }

    prev = cur;
    cur = far;
  }

  if (std::cin.fail()) {
    std::cerr << "Unexpected input";
    return 1;
  }

  if (prev == 0) {
    std::cerr << "Too short sequence";
    return 2;
  }

  std::cout << loc_min << '\n';
  std::cout << grt_lss << '\n';

  return 0;
}
