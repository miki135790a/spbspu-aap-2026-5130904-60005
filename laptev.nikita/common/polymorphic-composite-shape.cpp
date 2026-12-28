#include "polymorphic-composite-shape.hpp"

#include <utility>

#include "base-types.hpp"
#include "shape-utils.hpp"

namespace laptev
{
  PolymorphicCompositeShape::PolymorphicCompositeShape(const CompositeShape& shapes):
    shapes_(shapes)
  {}

  PolymorphicCompositeShape::PolymorphicCompositeShape(CompositeShape&& shapes) noexcept:
    shapes_(std::move(shapes))
  {}

  double PolymorphicCompositeShape::getArea() const
  {
    return shapes_.getArea();
  }

  rectangle_t PolymorphicCompositeShape::getFrameRect() const
  {
    return shapes_.getFrameRect();
  }

  void PolymorphicCompositeShape::move(const point_t& pos)
  {
    const point_t center = shapes_.getFrameRect().pos;
    move(pos.x - center.x, pos.y - center.y);
  }

  void PolymorphicCompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < shapes_.size(); ++i)
    {
      shapes_.get(i).move(dx, dy);
    }
  }

  void PolymorphicCompositeShape::scale(double k)
  {
    requirePositive(k, "PolymorphicCompositeShape: scaling factor must be finite and positive");

    const point_t center = shapes_.getFrameRect().pos;

    for (std::size_t i = 0; i < shapes_.size(); ++i)
    {
      scaleShapeRelativeToPoint(shapes_.get(i), center, k);
    }
  }

  PolymorphicCompositeShape* PolymorphicCompositeShape::clone() const
  {
    return new PolymorphicCompositeShape(*this);
  }

  Shape& PolymorphicCompositeShape::first()
  {
    return shapes_.first();
  }

  const Shape& PolymorphicCompositeShape::first() const
  {
    return shapes_.first();
  }

  Shape& PolymorphicCompositeShape::last()
  {
    return shapes_.last();
  }

  const Shape& PolymorphicCompositeShape::last() const
  {
    return shapes_.last();
  }

  Shape& PolymorphicCompositeShape::at(std::size_t index)
  {
    return shapes_.at(index);
  }

  const Shape& PolymorphicCompositeShape::at(std::size_t index) const
  {
    return shapes_.at(index);
  }

  Shape& PolymorphicCompositeShape::get(std::size_t index)
  {
    return shapes_.get(index);
  }

  const Shape& PolymorphicCompositeShape::get(std::size_t index) const
  {
    return shapes_.get(index);
  }

  void PolymorphicCompositeShape::remove(std::size_t index)
  {
    shapes_.remove(index);
  }

  void PolymorphicCompositeShape::dropFirst()
  {
    shapes_.dropFirst();
  }

  void PolymorphicCompositeShape::dropLast()
  {
    shapes_.dropLast();
  }

  void PolymorphicCompositeShape::clear() noexcept
  {
    shapes_.clear();
  }

  std::size_t PolymorphicCompositeShape::size() const noexcept
  {
    return shapes_.size();
  }

  bool PolymorphicCompositeShape::empty() const noexcept
  {
    return shapes_.empty();
  }
}
