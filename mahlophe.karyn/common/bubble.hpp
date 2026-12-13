#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include <shape.hpp>

namespace mahlophe {
  class Bubble: public Shape {
  public:
    Bubble(double radius, const point_t &circle_center, const point_t &anchor_center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    double radius_;
    point_t circle_center_;
    point_t anchor_center_;
  };
}

#endif
