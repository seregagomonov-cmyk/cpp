#include "matrix_print.hpp"

#include <algorithm>
#include <iomanip>
#include <ostream>

// Оба вида матриц передаём как массив указателей на строки.
// NOLINTBEGIN(cppcoreguidelines-pro-bounds-pointer-arithmetic)
namespace {
const std::size_t kLineLimit = 80;
const int kMaximumPrecision = 12;

const std::size_t kFixedSpace = 5;
const std::size_t kScientificSpace = 9;
}  // namespace

namespace matrix_print {
void Print(std::ostream& output, const double* const* values, std::size_t rows, std::size_t columns, int precision, Format format) {
    if (values == nullptr || rows == 0 || columns == 0 || precision < 0 || precision > kMaximumPrecision) {
        return;
    }
    for (std::size_t row = 0; row < rows; ++row) {
        if (values[row] == nullptr) {
            return;
        }
    }
    const bool scientific = format == Format::kScientific;
    const std::size_t width = static_cast<std::size_t>(precision) + (scientific ? kScientificSpace : kFixedSpace);
    const std::ios::fmtflags flags = output.flags();
    const std::streamsize oldPrecision = output.precision();
    output << std::uppercase << std::setprecision(precision) << (scientific ? std::scientific : std::fixed);
    // В одном блоке печатаем столько столбцов, сколько помещается в 80 символов.
    const std::size_t per_block = std::max(std::size_t{1}, kLineLimit / width);
    for (std::size_t first = 0; first < columns; first += per_block) {
        const std::size_t last = first + std::min(per_block, columns - first);
        output << "Columns " << first + 1 << ".." << last << '\n';
        for (std::size_t row = 0; row < rows; ++row) {
            for (std::size_t column = first; column < last; ++column) {
                output << std::setw(static_cast<int>(width)) << values[row][column];
            }
            output << '\n';
        }
        output << '\n';
    }
    output.flags(flags);
    output.precision(oldPrecision);
}
}  // namespace matrix_print
// NOLINTEND(cppcoreguidelines-pro-bounds-pointer-arithmetic)
