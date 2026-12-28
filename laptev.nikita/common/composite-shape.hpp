#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "base-types.hpp"
#include "shape.hpp"

namespace laptev
{
  class CompositeShape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape();

    void preappend(Shape* shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(Shape* shape) const;
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    void append(Shape* shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(Shape* shape) const;
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;

    void add(std::size_t pos, Shape* shape);
    void add(std::size_t pos, const CompositeShape& other);
    void add(std::size_t pos, CompositeShape&& other);
    CompositeShape add(std::size_t pos, Shape* shape) const;
    CompositeShape add(std::size_t pos, const CompositeShape& other) const;
    CompositeShape add(std::size_t pos, CompositeShape&& other) const;

    std::size_t premerge(Shape* shape);
    std::size_t premerge(const CompositeShape& other);
    std::size_t premerge(CompositeShape&& other);

    std::size_t merge(Shape* shape);
    std::size_t merge(const CompositeShape& other);
    std::size_t merge(CompositeShape&& other);

    std::size_t mergeAt(std::size_t pos, Shape* shape);
    std::size_t mergeAt(std::size_t pos, const CompositeShape& other);
    std::size_t mergeAt(std::size_t pos, CompositeShape&& other);

    std::size_t merge();
    CompositeShape merge() const;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    double getArea() const;
    rectangle_t getFrameRect() const;

    void swap(CompositeShape& other) noexcept;

  private:
    Shape** shapes_;
    std::size_t size_;

    bool contains(const Shape* shape) const noexcept;
    void checkIndex(std::size_t index) const;
    void checkPosition(std::size_t pos) const;
    void requireNotEmpty() const;

    void insertRaw(std::size_t pos, Shape* const* items, std::size_t count);
    void releaseAll() noexcept;

    void addShape(std::size_t pos, Shape* shape);
    std::size_t addCopies(std::size_t pos, const CompositeShape& other, bool skip_known);
    std::size_t addMoved(std::size_t pos, CompositeShape& other, bool merging);
    std::size_t mergeShape(std::size_t pos, Shape* shape);
    std::size_t removeDuplicateAddresses() noexcept;
  };
}

#endif
