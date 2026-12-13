#include <algorithm>
#include "../common/base-types.hpp"
#include "../common/bubble.hpp"
#include <cstddef>
#include <iostream>
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape.hpp"
#include <stdexcept>
#include "composite-shape.hpp"

namespace mahlophe {
  void scaleShapes(CompositeShape &shapes, const point_t &anchor, double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive");
    }
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      const rectangle_t before_frame = shapes.at(i).getFrameRect();
      shapes.at(i).move(anchor);
      const rectangle_t at_anchor_frame = shapes.at(i).getFrameRect();
      const double dx = before_frame.pos.x - at_anchor_frame.pos.x;
      const double dy = before_frame.pos.y - at_anchor_frame.pos.y;
      shapes.at(i).scale(k);
      shapes.at(i).move(dx * k, dy * k);
    }
  }

  double getTotalArea(const CompositeShape &shapes)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      total += shapes.at(i).getArea();
    }
    return total;
  }

  rectangle_t getOverallFrame(const CompositeShape &shapes)
  {
    if (shapes.empty()) {
      throw std::logic_error("Cannot compute overall frame of empty CompositeShape");
    }
    constexpr double half = 0.5;
    const rectangle_t first = shapes.at(0).getFrameRect();
    double min_x = first.pos.x - first.width * half;
    double max_x = first.pos.x + first.width * half;
    double min_y = first.pos.y - first.height * half;
    double max_y = first.pos.y + first.height * half;

    for (std::size_t i = 1; i < shapes.size(); ++i) {
      const rectangle_t frame = shapes.at(i).getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width * half);
      max_x = std::max(max_x, frame.pos.x + frame.width * half);
      min_y = std::min(min_y, frame.pos.y - frame.height * half);
      max_y = std::max(max_y, frame.pos.y + frame.height * half);
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    const point_t center{min_x + width * half, min_y + height * half};
    return {width, height, center};
  }

  void printShapesInfo(std::ostream &out, const CompositeShape &shapes)
  {
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      const rectangle_t frame = shapes.at(i).getFrameRect();
      out << "Shape " << (i + 1) << " area: " << shapes.at(i).getArea() << ", frame: (" << frame.width << ", "
          << frame.height << ") at (" << frame.pos.x << ", " << frame.pos.y << ")\n";
    }
    out << "Total area: " << getTotalArea(shapes) << "\n";
    const rectangle_t overall = getOverallFrame(shapes);
    out << "Overall frame: (" << overall.width << ", " << overall.height << ") at (" << overall.pos.x << ", "
        << overall.pos.y << ")\n";
  }
}

int main()
{
  try {
    constexpr double rect1_w = 4.0;
    constexpr double rect1_h = 2.0;
    constexpr mahlophe::point_t rect1_pos{1.0, 2.0};
    constexpr mahlophe::rectangle_t rect2_spec{3.0, 5.0, {-2.0, 1.0}};

    constexpr double bubble_r = 5.0;
    constexpr mahlophe::point_t bubble_circle_pos{0.0, 0.0};
    constexpr mahlophe::point_t bubble_anchor_pos{1.0, 1.0};

    constexpr double ring_inner = 2.0;
    constexpr double ring_outer = 4.0;
    constexpr mahlophe::point_t ring_pos{-3.0, -3.0};

    mahlophe::CompositeShape shapes;
    shapes.append(mahlophe::Rectangle(rect1_w, rect1_h, rect1_pos));
    shapes.preappend(mahlophe::Rectangle(rect2_spec));
    shapes.add(1, mahlophe::Bubble(bubble_r, bubble_circle_pos, bubble_anchor_pos));
    shapes.append(mahlophe::Ring(ring_inner, ring_outer, ring_pos));

    std::cout << "Before scaling:\n";
    mahlophe::printShapesInfo(std::cout, shapes);

    mahlophe::point_t scale_anchor{0.0, 0.0};
    double scale_factor = 1.0;
    if (!(std::cin >> scale_anchor.x >> scale_anchor.y >> scale_factor) || scale_factor <= 0.0) {
      std::cerr << "Invalid scaling parameters\n";
      return 1;
    }

    mahlophe::scaleShapes(shapes, scale_anchor, scale_factor);

    std::cout << "After scaling:\n";
    mahlophe::printShapesInfo(std::cout, shapes);
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
