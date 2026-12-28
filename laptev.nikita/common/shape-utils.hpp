#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <string>

#include "base-types.hpp"
#include "shape.hpp"

namespace laptev
{
  void requirePositive(double value, const char* message);

  double getTotalArea(const Shape* const* shapes, std::size_t count);

  rectangle_t getTotalFrameRect(const Shape* const* shapes, std::size_t count);

  void scaleShapeRelativeToPoint(Shape& shape, const point_t& center, double k);

  bool inputScalingParameters(point_t& scale_point, double& k);

  void printShapeInfo(const std::string& name, const Shape& shape);
  void printTotalInfo(double total_area, const rectangle_t& total_frame);
}

#endif
