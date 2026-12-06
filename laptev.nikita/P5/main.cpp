
#include <iostream>
#include <cmath>
#include <algorithm>
#include <string>
#include <cstddef>

namespace constants
{
  constexpr double half = 0.5;
  constexpr double two = 2.0;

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

struct point_t
{
  double x;
  double y;
};

struct rectangle_t
{
  double width;
  double height;
  point_t pos;
};

class Shape
{
public:
  virtual ~Shape() = default;

  virtual double getArea() const = 0;
  virtual rectangle_t getFrameRect() const = 0;
  virtual void move(const point_t& pos) = 0;
  virtual void move(double dx, double dy) = 0;
  virtual void scale(double k) = 0;
};

class Rectangle: public Shape
{
private:
  double width_;
  double height_;
  point_t pos_;

public:
  Rectangle(double width, double height, const point_t& pos):
    width_(width),
    height_(height),
    pos_(pos)
  {}

  double getArea() const override
  {
    return width_ * height_;
  }

  rectangle_t getFrameRect() const override
  {
    return {width_, height_, pos_};
  }

  void move(const point_t& pos) override
  {
    pos_ = pos;
  }

  void move(double dx, double dy) override
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void scale(double k) override
  {
    width_ *= k;
    height_ *= k;
  }
};

class Circle: public Shape
{
private:
  double radius_;
  point_t pos_;

public:
  Circle(double radius, const point_t& pos):
    radius_(radius),
    pos_(pos)
  {}

  double getArea() const override
  {
    return std::acos(-1.0) * radius_ * radius_;
  }

  rectangle_t getFrameRect() const override
  {
    return {radius_ * constants::two, radius_ * constants::two, pos_};
  }

  void move(const point_t& pos) override
  {
    pos_ = pos;
  }

  void move(double dx, double dy) override
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void scale(double k) override
  {
    radius_ *= k;
  }
};

class Diamond: public Shape
{
private:
  double diag_h_;
  double diag_v_;
  point_t pos_;

public:
  Diamond(double diag_h, double diag_v, const point_t& pos):
    diag_h_(diag_h),
    diag_v_(diag_v),
    pos_(pos)
  {}

  double getArea() const override
  {
    return constants::half * diag_h_ * diag_v_;
  }

  rectangle_t getFrameRect() const override
  {
    return {diag_h_, diag_v_, pos_};
  }

  void move(const point_t& pos) override
  {
    pos_ = pos;
  }

  void move(double dx, double dy) override
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void scale(double k) override
  {
    diag_h_ *= k;
    diag_v_ *= k;
  }
};

rectangle_t getTotalFrameRect(Shape* const* shapes, std::size_t count)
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

void printShapesInfo(Shape* const* shapes, const std::string* names, std::size_t count)
{
  double total_area = 0.0;

  for (std::size_t i = 0; i < count; ++i)
  {
    const double area = shapes[i]->getArea();
    const rectangle_t frame = shapes[i]->getFrameRect();

    total_area += area;

    std::cout << "Shape: " << names[i] << '\n'
              << "  Area: " << area << '\n'
              << "  Bounding rectangle: "
              << "width=" << frame.width << ", height=" << frame.height << ", center=(" << frame.pos.x << ", "
              << frame.pos.y << ")\n";
  }

  const rectangle_t total_frame = getTotalFrameRect(shapes, count);

  std::cout << "--------------------------------------------------\n"
            << "Total area of all shapes: " << total_area << '\n'
            << "Overall bounding rectangle: "
            << "width=" << total_frame.width << ", height=" << total_frame.height << ", center=(" << total_frame.pos.x
            << ", " << total_frame.pos.y << ")\n\n";
}

void scaleShapeRelativeToPoint(Shape* shape, const point_t& center, double k)
{
  const point_t shape_center = shape->getFrameRect().pos;

  const double dx = center.x + k * (shape_center.x - center.x) - shape_center.x;
  const double dy = center.y + k * (shape_center.y - center.y) - shape_center.y;

  shape->move(dx, dy);
  shape->scale(k);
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

int main()
{
  Rectangle rectangle(constants::rectangle_width, constants::rectangle_height, {0.0, 0.0});

  Circle circle(constants::circle_radius, {constants::circle_x, constants::circle_y});

  Diamond diamond(
      constants::diamond_horizontal, constants::diamond_vertical, {constants::diamond_x, constants::diamond_y});

  Shape* shapes[] = {&rectangle, &circle, &diamond};

  const std::string names[] = {"Rectangle", "Circle", "Diamond"};

  const std::size_t shapes_count = sizeof(shapes) / sizeof(shapes[0]);

  std::cout << "=== BEFORE SCALING ===\n";
  printShapesInfo(shapes, names, shapes_count);

  point_t scale_point;
  double k = 0.0;

  if (!inputScalingParameters(scale_point, k))
  {
    return 1;
  }

  for (std::size_t i = 0; i < shapes_count; ++i)
  {
    scaleShapeRelativeToPoint(shapes[i], scale_point, k);
  }

  std::cout << "\n=== AFTER SCALING ===\n";
  printShapesInfo(shapes, names, shapes_count);

  return 0;
}
