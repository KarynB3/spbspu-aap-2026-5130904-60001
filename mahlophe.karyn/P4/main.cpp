#include <cstddef>
#include <cstring>
#include <iostream>
#include <new>

namespace mahlophe {
  char *cmnSym(char *dest, const char *s1, const char *s2)
  {
    std::size_t n = 0;
    dest[0] = '\0';
    for (std::size_t i = 0; s1[i] != '\0'; ++i) {
      const bool in_second = std::strchr(s2, s1[i]) != nullptr;
      const bool in_dest = std::strchr(dest, s1[i]) != nullptr;
      if (in_second && !in_dest) {
        dest[n++] = s1[i];
        dest[n] = '\0';
      }
    }
    return dest;
  }

  int hasRep(const char *s)
  {
    for (std::size_t i = 0; s[i] != '\0'; ++i) {
      if (std::strchr(s + i + 1, s[i]) != nullptr) {
        return 1;
      }
    }
    return 0;
  }

  char *readLine(std::istream &in)
  {
    constexpr std::size_t init_cap = 16;
    std::size_t cap = init_cap;
    std::size_t len = 0;
    char *buf = new (std::nothrow) char[cap];
    if (!buf) {
      return nullptr;
    }
    char c = '\0';
    while (in.get(c) && c != '\n') {
      if (len + 1 == cap) {
        constexpr std::size_t growth_factor = 2;
        char *const bigger = new (std::nothrow) char[cap * growth_factor];
        if (!bigger) {
          delete[] buf;
          return nullptr;
        }
        std::memcpy(bigger, buf, len);
        delete[] buf;
        buf = bigger;
        cap *= growth_factor;
      }
      buf[len++] = c;
    }
    if (len == 0 && in.fail()) {
      delete[] buf;
      return nullptr;
    }
    buf[len] = '\0';
    return buf;
  }
}

int main()
{
  const char *const second = "abc_ef";
  char *const line = mahlophe::readLine(std::cin);
  if (!line) {
    if (std::cin.fail()) {
      std::cerr << "Error: no input\n";
    } else {
      std::cerr << "Error: cannot allocate memory\n";
    }
    return 1;
  }
  char *const result = new (std::nothrow) char[std::strlen(line) + 1];
  if (!result) {
    delete[] line;
    std::cerr << "Error: cannot allocate memory\n";
    return 1;
  }
  std::cout << mahlophe::cmnSym(result, line, second) << "\n";
  std::cout << mahlophe::hasRep(line) << "\n";
  delete[] result;
  delete[] line;
  return 0;
}
