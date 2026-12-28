#include "rectangle.hpp"

#include "base-types.hpp"
#include "shape-utils.hpp"

namespace laptev
{
  Rectangle::Rectangle(double width, double height, const point_t& pos):
    width_(width),
    height_(height),
    pos_(pos)
  {
    requirePositive(width_, "Rectangle: width must be finite and positive");
    requirePositive(height_, "Rectangle: height must be finite and positive");
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(double k)
  {
    requirePositive(k, "Rectangle: scaling factor must be finite and positive");
    width_ *= k;
    height_ *= k;
  }

  Rectangle* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
