#include "rectangle.hpp"
#include <stdexcept>

mahlophe::Rectangle::Rectangle(double width, double height, const point_t &pos):
  rect_{width, height, pos}
{
  if (width <= 0.0 || height <= 0.0) {
    throw std::invalid_argument("Invalid rectangle dimensions");
  }
}

mahlophe::Rectangle::Rectangle(const rectangle_t &rect):
  Rectangle(rect.width, rect.height, rect.pos)
{}

double mahlophe::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

mahlophe::rectangle_t mahlophe::Rectangle::getFrameRect() const
{
  return rect_;
}

void mahlophe::Rectangle::move(const point_t &pos)
{
  rect_.pos = pos;
}

void mahlophe::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void mahlophe::Rectangle::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Invalid scale factor");
  }
  rect_.width *= k;
  rect_.height *= k;
}

mahlophe::Shape *mahlophe::Rectangle::clone() const
{
  return new Rectangle(*this);
}
