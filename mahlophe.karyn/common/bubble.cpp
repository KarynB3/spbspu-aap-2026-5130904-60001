#include <bubble.hpp>
#include <cmath>
#include <stdexcept>

namespace {
  constexpr double pi = 3.14159265358979323846;
  constexpr double diameter_factor = 2.0;
}

mahlophe::Bubble::Bubble(double radius, const point_t &circle_center, const point_t &anchor_center):
  radius_(radius),
  circle_center_(circle_center),
  anchor_center_(anchor_center)
{
  if (radius_ <= 0.0) {
    throw std::invalid_argument("Invalid bubble radius");
  }
  const double dx = anchor_center_.x - circle_center_.x;
  const double dy = anchor_center_.y - circle_center_.y;
  const double dist_sq = dx * dx + dy * dy;
  if (dist_sq <= 0.0 || dist_sq >= radius_ * radius_) {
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
  return {side, side, circle_center_};
}

void mahlophe::Bubble::move(const point_t &pos)
{
  const double dx = pos.x - anchor_center_.x;
  const double dy = pos.y - anchor_center_.y;
  move(dx, dy);
}

void mahlophe::Bubble::move(double dx, double dy)
{
  circle_center_.x += dx;
  circle_center_.y += dy;
  anchor_center_.x += dx;
  anchor_center_.y += dy;
}

void mahlophe::Bubble::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  const double dx = circle_center_.x - anchor_center_.x;
  const double dy = circle_center_.y - anchor_center_.y;
  circle_center_.x = anchor_center_.x + dx * k;
  circle_center_.y = anchor_center_.y + dy * k;
  radius_ *= k;
}

mahlophe::Shape *mahlophe::Bubble::clone() const
{
  return new Bubble(*this);
}
