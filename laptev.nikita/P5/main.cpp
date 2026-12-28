#include <cstddef>
#include <exception>
#include <iostream>
#include <string>

#include "../common/base-types.hpp"
#include "../common/circle.hpp"
#include "../common/constants.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"

namespace laptev
{
  namespace constants
  {
    constexpr double rectangle_width = 10.0;
    constexpr double rectangle_height = 5.0;

    constexpr double circle_radius = 2.0;
    constexpr double circle_x = 5.0;
    constexpr double circle_y = 5.0;

    constexpr double diamond_horizontal = 4.0;
    constexpr double diamond_vertical = 6.0;
    constexpr double diamond_x = -5.0;
    constexpr double diamond_y = 2.0;
  }

  namespace
  {
    void printShapesInfo(const Shape* const* shapes, const std::string* names, std::size_t count)
    {
      for (std::size_t i = 0; i < count; ++i)
      {
        printShapeInfo(names[i], *shapes[i]);
      }

      printTotalInfo(getTotalArea(shapes, count), getTotalFrameRect(shapes, count));
    }

    void scaleShapesRelativeToPoint(Shape* const* shapes, std::size_t count, const point_t& center, double k)
    {
      for (std::size_t i = 0; i < count; ++i)
      {
        scaleShapeRelativeToPoint(*shapes[i], center, k);
      }
    }
  }
}

int main()
{
  try
  {
    laptev::Rectangle rectangle(laptev::constants::rectangle_width, laptev::constants::rectangle_height, {0.0, 0.0});

    laptev::Circle circle(laptev::constants::circle_radius, {laptev::constants::circle_x, laptev::constants::circle_y});

    laptev::Diamond diamond(laptev::constants::diamond_horizontal, laptev::constants::diamond_vertical,
        {laptev::constants::diamond_x, laptev::constants::diamond_y});

    laptev::Shape* const shapes[] = {&rectangle, &circle, &diamond};

    const std::string names[] = {"Rectangle", "Circle", "Diamond"};

    const std::size_t shapes_count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "=== BEFORE SCALING ===\n";
    laptev::printShapesInfo(shapes, names, shapes_count);

    laptev::point_t scale_point{0.0, 0.0};
    double k = 0.0;

    if (!laptev::inputScalingParameters(scale_point, k))
    {
      return laptev::constants::error_code;
    }

    laptev::scaleShapesRelativeToPoint(shapes, shapes_count, scale_point, k);

    std::cout << "\n=== AFTER SCALING ===\n";
    laptev::printShapesInfo(shapes, names, shapes_count);
  }
  catch (const std::exception& error)
  {
    std::cerr << "Error: " << error.what() << '\n';
    return laptev::constants::error_code;
  }

  return 0;
}
