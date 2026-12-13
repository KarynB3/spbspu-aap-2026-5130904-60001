#ifndef RING_HPP
#define RING_HPP

#include <shape.hpp>

namespace mahlophe {
  class Ring: public Shape {
  public:
    Ring(double inner_radius, double outer_radius, const point_t &center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    double inner_radius_;
    double outer_radius_;
    point_t center_;
  };
}

#endif
