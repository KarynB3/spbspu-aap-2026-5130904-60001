#include <cstddef>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>

namespace mahlophe {
  const std::size_t max_size = 10000;

  bool isValidMode(const char *mode)
  {
    return mode[1] == '\0' && (mode[0] == '1' || mode[0] == '2');
  }

  std::size_t countNonZeroDiagonals(const long long *matrix, std::size_t rows, std::size_t cols)
  {
    std::size_t count = 0;

    for (std::size_t offset = 1; offset < cols; ++offset) {
      bool contains_zero = false;
      const std::size_t length = (rows < cols - offset) ? rows : cols - offset;

      for (std::size_t i = 0; i < length; ++i) {
        const std::size_t index = i * cols + i + offset;

        if (matrix[index] == 0) {
          contains_zero = true;
          break;
        }
      }

      if (!contains_zero) {
        ++count;
      }
    }

    for (std::size_t offset = 1; offset < rows; ++offset) {
      bool contains_zero = false;
      const std::size_t length = (rows - offset < cols) ? rows - offset : cols;

      for (std::size_t j = 0; j < length; ++j) {
        const std::size_t index = (j + offset) * cols + j;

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

  void transformMatrix(long long *matrix, std::size_t rows, std::size_t cols)
  {
    for (std::size_t i = 0; i < rows; ++i) {
      for (std::size_t j = 0; j < cols; ++j) {
        const std::size_t top = i;
        const std::size_t left = j;
        const std::size_t bottom = rows - 1 - i;
        const std::size_t right = cols - 1 - j;

        std::size_t layer = top;

        if (left < layer) {
          layer = left;
        }

        if (bottom < layer) {
          layer = bottom;
        }

        if (right < layer) {
          layer = right;
        }

        const std::size_t index = i * cols + j;
        matrix[index] += static_cast< long long >(layer + 1);
      }
    }
  }

  void writeMatrix(std::ostream &output, const long long *matrix, std::size_t rows, std::size_t cols)
  {
    output << rows << ' ' << cols;

    for (std::size_t i = 0; i < rows * cols; ++i) {
      output << ' ' << matrix[i];
    }
  }
}

int main(int argc, char *argv[])
{
  if (argc != 4) {
    std::cerr << "Error: expected 3 arguments\n";
    return 1;
  }

  if (!mahlophe::isValidMode(argv[1])) {
    std::cerr << "Error: invalid mode\n";
    return 1;
  }

  const bool use_heap = argv[1][0] == '2';

  std::ifstream input(argv[2]);

  if (!input.is_open()) {
    std::cerr << "Error: cannot open input file\n";
    return 2;
  }

  long long rows_value = 0;
  long long cols_value = 0;

  if (!(input >> rows_value >> cols_value) || rows_value < 0 || cols_value < 0) {
    std::cerr << "Error: invalid matrix dimensions\n";
    return 2;
  }

  const std::size_t rows = static_cast< std::size_t >(rows_value);
  const std::size_t cols = static_cast< std::size_t >(cols_value);

  if (cols != 0 && rows > std::numeric_limits< std::size_t >::max() / cols) {
    std::cerr << "Error: matrix is too large\n";
    return 2;
  }

  const std::size_t size = rows * cols;

  if (size > std::numeric_limits< std::size_t >::max() / sizeof(long long)) {
    std::cerr << "Error: matrix is too large\n";
    return 2;
  }

  if (!use_heap && size > mahlophe::max_size) {
    std::cerr << "Error: matrix exceeds fixed array capacity\n";
    return 2;
  }

  long long fixed_matrix[mahlophe::max_size];
  long long *dynamic_matrix = nullptr;
  long long *matrix = fixed_matrix;

  if (use_heap) {
    if (size > 0) {
      dynamic_matrix = static_cast< long long * >(std::malloc(size * sizeof(long long)));

      if (dynamic_matrix == nullptr) {
        std::cerr << "Error: memory allocation failed\n";
        return 2;
      }

      matrix = dynamic_matrix;
    }
  }

  for (std::size_t i = 0; i < size; ++i) {
    if (!(input >> matrix[i])) {
      std::cerr << "Error: invalid or incomplete matrix data\n";
      std::free(dynamic_matrix);
      return 2;
    }
  }

  char extra_data = '\0';

  if (input >> extra_data) {
    std::cerr << "Error: unexpected data after matrix\n";
    std::free(dynamic_matrix);
    return 2;
  }

  const std::size_t diagonal_count = mahlophe::countNonZeroDiagonals(matrix, rows, cols);

  mahlophe::transformMatrix(matrix, rows, cols);

  std::ofstream output(argv[3]);

  if (!output.is_open()) {
    std::cerr << "Error: cannot open output file\n";
    std::free(dynamic_matrix);
    return 2;
  }

  output << diagonal_count << '\n';
  mahlophe::writeMatrix(output, matrix, rows, cols);
  output << '\n';

  std::free(dynamic_matrix);

  if (!output) {
    std::cerr << "Error: writing output failed\n";
    return 2;
  }

  return 0;
}
