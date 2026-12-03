#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "base-types.hpp"
#include "bubble.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "shape.hpp"

namespace mahlophe {
  void scaleShapes(Shape *const *shapes, std::size_t count, const point_t &anchor, double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    for (std::size_t i = 0; i < count; ++i) {
      const rectangle_t beforeFrame = shapes[i]->getFrameRect();
      shapes[i]->move(anchor);
      const rectangle_t atAnchorFrame = shapes[i]->getFrameRect();
      const double dx = beforeFrame.pos.x - atAnchorFrame.pos.x;
      const double dy = beforeFrame.pos.y - atAnchorFrame.pos.y;
      shapes[i]->scale(k);
      shapes[i]->move(dx * k, dy * k);
    }
  }

  double getTotalArea(const Shape *const *shapes, std::size_t count)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      total += shapes[i]->getArea();
    }
    return total;
  }

  rectangle_t getOverallFrame(const Shape *const *shapes, std::size_t count)
  {
    constexpr double half = 0.5;
    const rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width * half;
    double maxX = first.pos.x + first.width * half;
    double minY = first.pos.y - first.height * half;
    double maxY = first.pos.y + first.height * half;

    for (std::size_t i = 1; i < count; ++i) {
      const rectangle_t frame = shapes[i]->getFrameRect();
      minX = std::min(minX, frame.pos.x - frame.width * half);
      maxX = std::max(maxX, frame.pos.x + frame.width * half);
      minY = std::min(minY, frame.pos.y - frame.height * half);
      maxY = std::max(maxY, frame.pos.y + frame.height * half);
    }

    const double width = maxX - minX;
    const double height = maxY - minY;
    const point_t center{minX + width * half, minY + height * half};
    return {width, height, center};
  }

  void printShapesInfo(std::ostream &out, const Shape *const *shapes, std::size_t count)
  {
    for (std::size_t i = 0; i < count; ++i) {
      const rectangle_t frame = shapes[i]->getFrameRect();
      out << "Shape " << (i + 1) << " area: " << shapes[i]->getArea() << ", frame: (" << frame.width << ", "
          << frame.height << ") at (" << frame.pos.x << ", " << frame.pos.y << ")\n";
    }
    out << "Total area: " << getTotalArea(shapes, count) << "\n";
    const rectangle_t overall = getOverallFrame(shapes, count);
    out << "Overall frame: (" << overall.width << ", " << overall.height << ") at (" << overall.pos.x << ", "
        << overall.pos.y << ")\n";
  }
}

int main()
{
  try {
    constexpr double rect1W = 4.0;
    constexpr double rect1H = 2.0;
    constexpr mahlophe::point_t rect1Pos{1.0, 2.0};
    constexpr mahlophe::rectangle_t rect2Spec{3.0, 5.0, {-2.0, 1.0}};

    constexpr double bubbleR = 5.0;
    constexpr mahlophe::point_t bubbleCirclePos{0.0, 0.0};
    constexpr mahlophe::point_t bubbleAnchorPos{1.0, 1.0};

    constexpr double ringInner = 2.0;
    constexpr double ringOuter = 4.0;
    constexpr mahlophe::point_t ringPos{-3.0, -3.0};

    mahlophe::Rectangle rect1(rect1W, rect1H, rect1Pos);
    mahlophe::Rectangle rect2(rect2Spec);
    mahlophe::Bubble bubble(bubbleR, bubbleCirclePos, bubbleAnchorPos);
    mahlophe::Ring ring(ringInner, ringOuter, ringPos);

    constexpr std::size_t shapeCount = 4;
    mahlophe::Shape *shapes[shapeCount] = {&rect1, &rect2, &bubble, &ring};

    std::cout << "Before scaling:\n";
    mahlophe::printShapesInfo(std::cout, shapes, shapeCount);

    mahlophe::point_t scaleAnchor{0.0, 0.0};
    double scaleFactor = 1.0;
    if (!(std::cin >> scaleAnchor.x >> scaleAnchor.y >> scaleFactor) || scaleFactor <= 0.0) {
      std::cerr << "Invalid scaling parameters\n";
      return 1;
    }

    mahlophe::scaleShapes(shapes, shapeCount, scaleAnchor, scaleFactor);

    std::cout << "After scaling:\n";
    mahlophe::printShapesInfo(std::cout, shapes, shapeCount);
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
