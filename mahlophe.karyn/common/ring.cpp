#include <ring.hpp>
#include <stdexcept>

namespace {
  constexpr double pi = 3.14159265358979323846;
  constexpr double diameter_factor = 2.0;
}

mahlophe::Ring::Ring(double inner_radius, double outer_radius, const point_t &center):
  inner_radius_(inner_radius),
  outer_radius_(outer_radius),
  center_(center)
{
  if (inner_radius_ <= 0.0 || outer_radius_ <= inner_radius_) {
    throw std::invalid_argument("Invalid ring radii");
  }
}

double mahlophe::Ring::getArea() const
{
  return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

mahlophe::rectangle_t mahlophe::Ring::getFrameRect() const
{
  const double side = diameter_factor * outer_radius_;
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
  inner_radius_ *= k;
  outer_radius_ *= k;
}

mahlophe::Shape *mahlophe::Ring::clone() const
{
  return new Ring(*this);
}
