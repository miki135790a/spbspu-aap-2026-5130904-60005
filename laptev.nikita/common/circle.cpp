#include "circle.hpp"

#include "base-types.hpp"
#include "constants.hpp"
#include "shape-utils.hpp"

namespace laptev
{
  Circle::Circle(double radius, const point_t& pos):
    radius_(radius),
    pos_(pos)
  {
    requirePositive(radius_, "Circle: radius must be finite and positive");
  }

  double Circle::getArea() const
  {
    return constants::pi * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    return {radius_ * constants::two, radius_ * constants::two, pos_};
  }

  void Circle::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Circle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Circle::scale(double k)
  {
    requirePositive(k, "Circle: scaling factor must be finite and positive");
    radius_ *= k;
  }

  Circle* Circle::clone() const
  {
    return new Circle(*this);
  }
}
