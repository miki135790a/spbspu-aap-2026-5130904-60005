#include "shape-utils.hpp"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>

#include "base-types.hpp"
#include "constants.hpp"

namespace laptev
{
  void requirePositive(double value, const char* message)
  {
    if (!std::isfinite(value) || value <= 0.0)
    {
      throw std::invalid_argument(message);
    }
  }

  double getTotalArea(const Shape* const* shapes, std::size_t count)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < count; ++i)
    {
      total_area += shapes[i]->getArea();
    }

    return total_area;
  }

  rectangle_t getTotalFrameRect(const Shape* const* shapes, std::size_t count)
  {
    if (count == 0)
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }

    const rectangle_t first = shapes[0]->getFrameRect();

    double min_x = first.pos.x - first.width * constants::half;
    double max_x = first.pos.x + first.width * constants::half;
    double min_y = first.pos.y - first.height * constants::half;
    double max_y = first.pos.y + first.height * constants::half;

    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t rect = shapes[i]->getFrameRect();

      min_x = std::min(min_x, rect.pos.x - rect.width * constants::half);
      max_x = std::max(max_x, rect.pos.x + rect.width * constants::half);
      min_y = std::min(min_y, rect.pos.y - rect.height * constants::half);
      max_y = std::max(max_y, rect.pos.y + rect.height * constants::half);
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) * constants::half, (min_y + max_y) * constants::half}};
  }

  void scaleShapeRelativeToPoint(Shape& shape, const point_t& center, double k)
  {
    requirePositive(k, "scaling factor must be finite and positive");

    const point_t shape_center = shape.getFrameRect().pos;

    const double dx = center.x + k * (shape_center.x - center.x) - shape_center.x;
    const double dy = center.y + k * (shape_center.y - center.y) - shape_center.y;

    shape.move(dx, dy);
    shape.scale(k);
  }

  bool inputScalingParameters(point_t& scale_point, double& k)
  {
    std::cout << "Enter point coordinates (x y), "
              << "relative to which scaling will be performed: ";

    if (!(std::cin >> scale_point.x >> scale_point.y))
    {
      std::cerr << "Error entering point coordinates.\n";
      return false;
    }

    if (!std::isfinite(scale_point.x) || !std::isfinite(scale_point.y))
    {
      std::cerr << "Error: "
                << "coordinates must be finite numbers.\n";
      return false;
    }

    std::cout << "Enter scaling factor: ";

    if (!(std::cin >> k))
    {
      std::cerr << "Error entering "
                << "scaling factor.\n";
      return false;
    }

    if (!std::isfinite(k) || k <= 0.0)
    {
      std::cerr << "Error: scaling factor "
                << "must be finite and strictly positive.\n";
      return false;
    }

    return true;
  }

  void printShapeInfo(const std::string& name, const Shape& shape)
  {
    const rectangle_t frame = shape.getFrameRect();

    std::cout << "Shape: " << name << '\n'
              << "  Area: " << shape.getArea() << '\n'
              << "  Bounding rectangle: "
              << "width=" << frame.width << ", height=" << frame.height << ", center=(" << frame.pos.x << ", "
              << frame.pos.y << ")\n";
  }

  void printTotalInfo(double total_area, const rectangle_t& total_frame)
  {
    std::cout << "--------------------------------------------------\n"
              << "Total area of all shapes: " << total_area << '\n'
              << "Overall bounding rectangle: "
              << "width=" << total_frame.width << ", height=" << total_frame.height << ", center=(" << total_frame.pos.x
              << ", " << total_frame.pos.y << ")\n\n";
  }
}
