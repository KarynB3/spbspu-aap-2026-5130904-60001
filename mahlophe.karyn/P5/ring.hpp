#ifndef RING_HPP
#define RING_HPP

#include "shape.hpp"

namespace mahlophe {
  class Ring: public Shape {
  public:
    Ring(double innerRadius, double outerRadius, const point_t &center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    double innerRadius_;
    double outerRadius_;
    point_t center_;
  };
}

#endif
