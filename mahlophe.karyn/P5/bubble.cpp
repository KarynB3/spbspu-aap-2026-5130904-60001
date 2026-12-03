#include "bubble.hpp"
#include <cmath>
#include <stdexcept>

namespace {
  constexpr double pi = 3.14159265358979323846;
  constexpr double diameter_factor = 2.0;
}

mahlophe::Bubble::Bubble(double radius, const point_t &circleCenter, const point_t &anchorCenter):
  radius_(radius),
  circleCenter_(circleCenter),
  anchorCenter_(anchorCenter)
{
  if (radius_ <= 0.0) {
    throw std::invalid_argument("Invalid bubble radius");
  }
  const double dx = anchorCenter_.x - circleCenter_.x;
  const double dy = anchorCenter_.y - circleCenter_.y;
  const double distSq = dx * dx + dy * dy;
  if (distSq <= 0.0 || distSq >= radius_ * radius_) {
    throw std::invalid_argument("Bubble center must be strictly inside circle and distinct from circle center");
  }
}

double mahlophe::Bubble::getArea() const
{
  return pi * radius_ * radius_;
}

mahlophe::rectangle_t mahlophe::Bubble::getFrameRect() const
{
  const double side = diameter_factor * radius_;
  return {side, side, circleCenter_};
}

void mahlophe::Bubble::move(const point_t &pos)
{
  const double dx = pos.x - anchorCenter_.x;
  const double dy = pos.y - anchorCenter_.y;
  move(dx, dy);
}

void mahlophe::Bubble::move(double dx, double dy)
{
  circleCenter_.x += dx;
  circleCenter_.y += dy;
  anchorCenter_.x += dx;
  anchorCenter_.y += dy;
}

void mahlophe::Bubble::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  const double dx = circleCenter_.x - anchorCenter_.x;
  const double dy = circleCenter_.y - anchorCenter_.y;
  circleCenter_.x = anchorCenter_.x + dx * k;
  circleCenter_.y = anchorCenter_.y + dy * k;
  radius_ *= k;
}
