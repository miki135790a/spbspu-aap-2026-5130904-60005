
#include <iostream>
#include <cmath>
#include <algorithm>
#include <string>
#include <cstddef>

struct point_t {
    double x;
    double y;
};

struct rectangle_t {
    double width;
    double height;
    point_t pos;
};

class Shape {
public:
    virtual ~Shape() = default;

    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(const point_t& pos) = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void scale(double k) = 0;
};

class Rectangle : public Shape {
private:
    double width_;
    double height_;
    point_t pos_;

public:
    Rectangle(double width, double height, const point_t& pos)
        : width_(width), height_(height), pos_(pos) {}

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

class Circle : public Shape {
private:
    double radius_;
    point_t pos_;

public:
    Circle(double radius, const point_t& pos)
        : radius_(radius), pos_(pos) {}

    double getArea() const override
    {
        return std::acos(-1.0) * radius_ * radius_;
    }

    rectangle_t getFrameRect() const override
    {
        return {radius_ * 2.0, radius_ * 2.0, pos_};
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

class Diamond : public Shape {
private:
    double diag_h_;
    double diag_v_;
    point_t pos_;

public:
    Diamond(double diag_h, double diag_v, const point_t& pos)
        : diag_h_(diag_h), diag_v_(diag_v), pos_(pos) {}

    double getArea() const override
    {
        return 0.5 * diag_h_ * diag_v_;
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
    if (count == 0) {
        return {0.0, 0.0, {0.0, 0.0}};
    }

    rectangle_t first = shapes[0]->getFrameRect();

    double min_x = first.pos.x - first.width / 2.0;
    double max_x = first.pos.x + first.width / 2.0;
    double min_y = first.pos.y - first.height / 2.0;
    double max_y = first.pos.y + first.height / 2.0;

    for (std::size_t i = 1; i < count; ++i) {
        rectangle_t rect = shapes[i]->getFrameRect();

        min_x = std::min(min_x, rect.pos.x - rect.width / 2.0);
        max_x = std::max(max_x, rect.pos.x + rect.width / 2.0);
        min_y = std::min(min_y, rect.pos.y - rect.height / 2.0);
        max_y = std::max(max_y, rect.pos.y + rect.height / 2.0);
    }

    return {
        max_x - min_x,
        max_y - min_y,
        {(min_x + max_x) / 2.0, (min_y + max_y) / 2.0}
    };
}

void printShapesInfo(Shape* const* shapes, const std::string* names,
                     std::size_t count)
{
    double total_area = 0.0;

    for (std::size_t i = 0; i < count; ++i) {
        double area = shapes[i]->getArea();
        rectangle_t frame = shapes[i]->getFrameRect();

        total_area += area;

        std::cout << "Фигура: " << names[i] << '\n'
                  << "  Площадь: " << area << '\n'
                  << "  Ограничивающий прямоугольник: ширина="
                  << frame.width
                  << ", высота=" << frame.height
                  << ", центр=(" << frame.pos.x
                  << ", " << frame.pos.y << ")\n";
    }

    rectangle_t total_frame = getTotalFrameRect(shapes, count);

    std::cout << "--------------------------------------------------\n"
              << "Суммарная площадь всех фигур: " << total_area << '\n'
              << "Общий ограничивающий прямоугольник: ширина="
              << total_frame.width
              << ", высота=" << total_frame.height
              << ", центр=(" << total_frame.pos.x
              << ", " << total_frame.pos.y << ")\n\n";
}

void scaleShapeRelativeToPoint(Shape* shape, const point_t& center,
                               double k)
{
    point_t shape_center = shape->getFrameRect().pos;

    double dx = center.x + k * (shape_center.x - center.x) - shape_center.x;
    double dy = center.y + k * (shape_center.y - center.y) - shape_center.y;

    shape->move(dx, dy);
    shape->scale(k);
}

bool inputScalingParameters(point_t& scale_point, double& k)
{
    std::cout << "Введите координаты точки (x y), относительно которой будет масштабирование: ";

    if (!(std::cin >> scale_point.x >> scale_point.y)) {
        std::cerr << "Ошибка ввода координат точки.\n";
        return false;
    }

    if (!std::isfinite(scale_point.x) || !std::isfinite(scale_point.y)) {
        std::cerr << "Ошибка: координаты должны быть конечными числами.\n";
        return false;
    }

    std::cout << "Введите коэффициент масштабирования: ";

    if (!(std::cin >> k)) {
        std::cerr << "Ошибка ввода коэффициента масштабирования.\n";
        return false;
    }

    if (!std::isfinite(k) || k <= 0.0) {
        std::cerr << "Ошибка: коэффициент масштабирования должен быть конечным и строго положительным.\n";
        return false;
    }

    return true;
}

int main()
{
    Rectangle rectangle(10.0, 5.0, {0.0, 0.0});
    Circle circle(2.0, {5.0, 5.0});
    Diamond diamond(4.0, 6.0, {-5.0, 2.0});

    Shape* shapes[] = {&rectangle, &circle, &diamond};

    const std::string names[] = {
        "Rectangle",
        "Circle",
        "Diamond"
    };

    const std::size_t shapes_count = sizeof(shapes) / sizeof(shapes[0]);

    std::cout << "=== ДО МАСШТАБИРОВАНИЯ ===\n";
    printShapesInfo(shapes, names, shapes_count);

    point_t scale_point;
    double k;

    if (!inputScalingParameters(scale_point, k)) {
        return 1;
    }

    for (std::size_t i = 0; i < shapes_count; ++i) {
        scaleShapeRelativeToPoint(shapes[i], scale_point, k);
    }

    std::cout << "\n=== ПОСЛЕ МАСШТАБИРОВАНИЯ ===\n";
    printShapesInfo(shapes, names, shapes_count);

    return 0;
}
