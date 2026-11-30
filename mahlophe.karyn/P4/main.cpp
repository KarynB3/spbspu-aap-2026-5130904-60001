#include <cstddef>
#include <cstring>
#include <iostream>
#include <new>

namespace mahlophe {
char *cmn_sym(char *dest, const char *s1, const char *s2) {
  size_t n = 0;
  dest[0] = '\0';
  for (size_t i = 0; s1[i] != '\0'; ++i) {
    if (std::strchr(s2, s1[i]) != nullptr &&
        std::strchr(dest, s1[i]) == nullptr) {
      dest[n++] = s1[i];
      dest[n] = '\0';
    }
  }
  return dest;
}

int has_rep(const char *s) {
  for (size_t i = 0; s[i] != '\0'; ++i) {
    if (std::strchr(s + i + 1, s[i]) != nullptr) {
      return 1;
    }
  }
  return 0;
}

char *read_line(std::istream &in) {
  size_t cap = 16;
  size_t len = 0;
  char *buf = new (std::nothrow) char[cap];
  if (!buf) {
    return nullptr;
  }
  char c = '\0';
  while (in.get(c) && c != '\n') {
    if (len + 1 == cap) {
      char *bigger = new (std::nothrow) char[cap * 2];
      if (!bigger) {
        delete[] buf;
        return nullptr;
      }
      std::memcpy(bigger, buf, len);
      delete[] buf;
      buf = bigger;
      cap *= 2;
    }
    buf[len++] = c;
  }
  buf[len] = '\0';
  return buf;
}
} // namespace mahlophe

int main() {
  const char *second = "abc_ef";

  char *line = mahlophe::read_line(std::cin);
  if (!line) {
    std::cerr << "Error: cannot allocate memory for input\n";
    return 1;
  }

  char *result = new (std::nothrow) char[std::strlen(line) + 1];
  if (!result) {
    delete[] line;
    std::cerr << "Error: cannot allocate memory for result\n";
    return 1;
  }

  std::cout << mahlophe::cmn_sym(result, line, second) << "\n";
  std::cout << mahlophe::has_rep(line) << "\n";

  delete[] result;
  delete[] line;
  return 0;
}
