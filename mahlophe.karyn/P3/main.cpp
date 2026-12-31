#include <cstddef>
#include <fstream>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace mahlophe
{
  constexpr int EXIT_OK = 0;
  constexpr int EXIT_ARG_ERROR = 1;
  constexpr int EXIT_DATA_ERROR = 2;

  const size_t MAX_SIZE = 10000;

  bool isValidMode(const char * mode)
  {
    return mode[1] == '\0' && (mode[0] == '1' || mode[0] == '2');
  }

  size_t countNonZeroDiagonals(const long long * matrix, size_t rows, size_t cols)
  {
    size_t count = 0;

    for (size_t offset = 1; offset < cols; ++offset) {
      bool contains_zero = false;
      const size_t length = (rows < cols - offset) ? rows : cols - offset;

      for (size_t i = 0; i < length; ++i) {
        const size_t index = i * cols + i + offset;

        if (matrix[index] == 0) {
          contains_zero = true;
          break;
        }
      }

      if (!contains_zero) {
        ++count;
      }
    }

    for (size_t offset = 1; offset < rows; ++offset) {
      bool contains_zero = false;
      const size_t length = (rows - offset < cols) ? rows - offset : cols;

      for (size_t j = 0; j < length; ++j) {
        const size_t index = (j + offset) * cols + j;

        if (matrix[index] == 0) {
          contains_zero = true;
          break;
        }
      }

      if (!contains_zero) {
        ++count;
      }
    }

    return count;
  }

  void transformMatrix(long long * matrix, size_t rows, size_t cols)
  {
    for (size_t i = 0; i < rows; ++i) {
      for (size_t j = 0; j < cols; ++j) {
        const size_t top = i;
        const size_t left = j;
        const size_t bottom = rows - 1 - i;
        const size_t right = cols - 1 - j;

        size_t layer = top;

        if (left < layer) {
          layer = left;
        }

        if (bottom < layer) {
          layer = bottom;
        }

        if (right < layer) {
          layer = right;
        }

        const size_t index = i * cols + j;
        matrix[index] += static_cast< long long >(layer + 1);
      }
    }
  }

  void writeMatrix(std::ostream & output, const long long * matrix, size_t rows, size_t cols)
  {
    output << rows << ' ' << cols;

    for (size_t i = 0; i < rows * cols; ++i) {
      output << ' ' << matrix[i];
    }
  }
}

int main(int argc, char * argv[])
{
  if (argc != 4) {
    std::cerr << "Error: expected 3 arguments\n";
    return mahlophe::EXIT_ARG_ERROR;
  }

  if (!mahlophe::isValidMode(argv[1])) {
    std::cerr << "Error: invalid mode\n";
    return mahlophe::EXIT_ARG_ERROR;
  }

  const bool use_heap = argv[1][0] == '2';

  std::ifstream input(argv[2]);

  if (!input.is_open()) {
    std::cerr << "Error: cannot open input file\n";
    return mahlophe::EXIT_DATA_ERROR;
  }

  long long rows_value = 0;
  long long cols_value = 0;

  if (!(input >> rows_value >> cols_value) || rows_value < 0 || cols_value < 0) {
    std::cerr << "Error: invalid matrix dimensions\n";
    return mahlophe::EXIT_DATA_ERROR;
  }

  const size_t rows = static_cast< size_t >(rows_value);
  const size_t cols = static_cast< size_t >(cols_value);
  if (cols != 0 && rows > std::numeric_limits< size_t >::max() / cols) {
    std::cerr << "Error: matrix is too large\n";
    return mahlophe::EXIT_DATA_ERROR;
  }

  const size_t size = rows * cols;

  if (!use_heap && size > mahlophe::MAX_SIZE) {
    std::cerr << "Error: matrix exceeds fixed array capacity\n";
    return mahlophe::EXIT_DATA_ERROR;
  }

  long long fixed_matrix[mahlophe::MAX_SIZE];
  long long * dynamic_matrix = nullptr;
  long long * matrix = fixed_matrix;

  if (use_heap) {
    try {
      dynamic_matrix = static_cast< long long * >(std::malloc(size * sizeof(long long)));
    } catch (const std::bad_alloc &) {
      std::cerr << "Error: memory allocation failed\n";
      return mahlophe::EXIT_DATA_ERROR;
    }
    matrix = dynamic_matrix;
  }

  for (size_t i = 0; i < size; ++i) {
    if (!(input >> matrix[i])) {
      std::cerr << "Error: invalid or incomplete matrix data\n";
      std::free(dynamic_matrix);
      return mahlophe::EXIT_DATA_ERROR;
    }
  }

  char extra_data = '\0';

  if (input >> extra_data) {
    std::cerr << "Error: unexpected data after matrix\n";
    std::free(dynamic_matrix);
    return mahlophe::EXIT_DATA_ERROR;
  }const size_t diagonal_count = mahlophe::countNonZeroDiagonals(matrix, rows, cols);

  mahlophe::transformMatrix(matrix, rows, cols);

  std::ofstream output(argv[3]);

  if (!output.is_open()) {
    std::cerr << "Error: cannot open output file\n";
    std::free(dynamic_matrix);
    return mahlophe::EXIT_DATA_ERROR;
  }

  output << diagonal_count << '\n';
  mahlophe::writeMatrix(output, matrix, rows, cols);
  output << '\n';

  std::free(dynamic_matrix);

  if (!output) {
    std::cerr << "Error: writing output failed\n";
    return mahlophe::EXIT_DATA_ERROR;
  }

  return mahlophe::EXIT_OK;
}
