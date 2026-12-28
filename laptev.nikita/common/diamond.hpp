#ifndef DIAMOND_HPP
#define DIAMOND_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace laptev
{
  class Diamond: public Shape
  {
  private:
    double diag_h_;
    double diag_v_;
    point_t pos_;

  public:
    Diamond(double diag_h, double diag_v, const point_t& pos);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Diamond* clone() const override;
  };
}

#endif
