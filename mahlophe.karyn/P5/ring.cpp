#include "ring.hpp"
#include <stdexcept>

namespace {
  constexpr double pi = 3.14159265358979323846;
  constexpr double diameter_factor = 2.0;
}

mahlophe::Ring::Ring(double innerRadius, double outerRadius, const point_t &center):
  innerRadius_(innerRadius),
  outerRadius_(outerRadius),
  center_(center)
{
  if (innerRadius_ <= 0.0 || outerRadius_ <= innerRadius_) {
    throw std::invalid_argument("Invalid ring radii");
  }
}

double mahlophe::Ring::getArea() const
{
  return pi * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
}

mahlophe::rectangle_t mahlophe::Ring::getFrameRect() const
{
  const double side = diameter_factor * outerRadius_;
  return {side, side, center_};
}

void mahlophe::Ring::move(const point_t &pos)
{
  center_ = pos;
}

void mahlophe::Ring::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void mahlophe::Ring::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  innerRadius_ *= k;
  outerRadius_ *= k;
}
