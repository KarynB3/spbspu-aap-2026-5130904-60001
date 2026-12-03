#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace mahlophe {
  class Bubble: public Shape {
  public:
    Bubble(double radius, const point_t &circleCenter, const point_t &anchorCenter);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    double radius_;
    point_t circleCenter_;
    point_t anchorCenter_;
  };
}

#endif
