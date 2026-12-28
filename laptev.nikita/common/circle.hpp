#ifndef CIRCLE_HPP
#define CIRCLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace laptev
{
  class Circle: public Shape
  {
  private:
    double radius_;
    point_t pos_;

  public:
    Circle(double radius, const point_t& pos);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Circle* clone() const override;
  };
}

#endif
