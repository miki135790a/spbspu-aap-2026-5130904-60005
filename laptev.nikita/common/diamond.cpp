#include "diamond.hpp"

#include "base-types.hpp"
#include "constants.hpp"
#include "shape-utils.hpp"

namespace laptev
{
  Diamond::Diamond(double diag_h, double diag_v, const point_t& pos):
    diag_h_(diag_h),
    diag_v_(diag_v),
    pos_(pos)
  {
    requirePositive(diag_h_, "Diamond: horizontal diagonal must be finite and positive");
    requirePositive(diag_v_, "Diamond: vertical diagonal must be finite and positive");
  }

  double Diamond::getArea() const
  {
    return constants::half * diag_h_ * diag_v_;
  }

  rectangle_t Diamond::getFrameRect() const
  {
    return {diag_h_, diag_v_, pos_};
  }

  void Diamond::move(const point_t& pos)
  {
    pos_ = pos;
  }

  void Diamond::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Diamond::scale(double k)
  {
    requirePositive(k, "Diamond: scaling factor must be finite and positive");
    diag_h_ *= k;
    diag_v_ *= k;
  }

  Diamond* Diamond::clone() const
  {
    return new Diamond(*this);
  }
}
