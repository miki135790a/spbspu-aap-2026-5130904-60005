#include "composite-shape.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "base-types.hpp"
#include "shape-utils.hpp"
#include "shape.hpp"

namespace laptev
{
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0)
  {
    addCopies(0, other, false);
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    CompositeShape copy(other);
    swap(copy);
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::preappend(Shape* shape)
  {
    addShape(0, shape);
  }

  void CompositeShape::preappend(const CompositeShape& other)
  {
    addCopies(0, other, false);
  }

  void CompositeShape::preappend(CompositeShape&& other)
  {
    addMoved(0, other, false);
  }

  CompositeShape CompositeShape::preappend(Shape* shape) const
  {
    CompositeShape result(*this);
    result.preappend(shape);
    return result;
  }

  CompositeShape CompositeShape::preappend(const CompositeShape& other) const
  {
    CompositeShape result(*this);
    result.preappend(other);
    return result;
  }

  CompositeShape CompositeShape::preappend(CompositeShape&& other) const
  {
    CompositeShape result(*this);
    result.preappend(std::move(other));
    return result;
  }

  void CompositeShape::append(Shape* shape)
  {
    addShape(size_, shape);
  }

  void CompositeShape::append(const CompositeShape& other)
  {
    addCopies(size_, other, false);
  }

  void CompositeShape::append(CompositeShape&& other)
  {
    addMoved(size_, other, false);
  }

  CompositeShape CompositeShape::append(Shape* shape) const
  {
    CompositeShape result(*this);
    result.append(shape);
    return result;
  }

  CompositeShape CompositeShape::append(const CompositeShape& other) const
  {
    CompositeShape result(*this);
    result.append(other);
    return result;
  }

  CompositeShape CompositeShape::append(CompositeShape&& other) const
  {
    CompositeShape result(*this);
    result.append(std::move(other));
    return result;
  }

  void CompositeShape::add(std::size_t pos, Shape* shape)
  {
    addShape(pos, shape);
  }

  void CompositeShape::add(std::size_t pos, const CompositeShape& other)
  {
    addCopies(pos, other, false);
  }

  void CompositeShape::add(std::size_t pos, CompositeShape&& other)
  {
    addMoved(pos, other, false);
  }

  CompositeShape CompositeShape::add(std::size_t pos, Shape* shape) const
  {
    CompositeShape result(*this);
    result.add(pos, shape);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t pos, const CompositeShape& other) const
  {
    CompositeShape result(*this);
    result.add(pos, other);
    return result;
  }

  CompositeShape CompositeShape::add(std::size_t pos, CompositeShape&& other) const
  {
    CompositeShape result(*this);
    result.add(pos, std::move(other));
    return result;
  }

  std::size_t CompositeShape::premerge(Shape* shape)
  {
    return mergeShape(0, shape);
  }

  std::size_t CompositeShape::premerge(const CompositeShape& other)
  {
    return addCopies(0, other, true);
  }

  std::size_t CompositeShape::premerge(CompositeShape&& other)
  {
    return addMoved(0, other, true);
  }

  std::size_t CompositeShape::merge(Shape* shape)
  {
    return mergeShape(size_, shape);
  }

  std::size_t CompositeShape::merge(const CompositeShape& other)
  {
    return addCopies(size_, other, true);
  }

  std::size_t CompositeShape::merge(CompositeShape&& other)
  {
    return addMoved(size_, other, true);
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, Shape* shape)
  {
    return mergeShape(pos, shape);
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, const CompositeShape& other)
  {
    return addCopies(pos, other, true);
  }

  std::size_t CompositeShape::mergeAt(std::size_t pos, CompositeShape&& other)
  {
    return addMoved(pos, other, true);
  }

  std::size_t CompositeShape::merge()
  {
    return removeDuplicateAddresses();
  }

  CompositeShape CompositeShape::merge() const
  {
    CompositeShape result(*this);
    result.removeDuplicateAddresses();
    return result;
  }

  Shape& CompositeShape::first()
  {
    requireNotEmpty();
    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    requireNotEmpty();
    return *shapes_[0];
  }

  Shape& CompositeShape::last()
  {
    requireNotEmpty();
    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    requireNotEmpty();
    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    checkIndex(index);
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    checkIndex(index);
    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    checkIndex(index);

    const Shape* const victim = shapes_[index];
    std::copy(shapes_ + index + 1, shapes_ + size_, shapes_ + index);
    --size_;
    delete victim;
  }

  void CompositeShape::dropFirst()
  {
    requireNotEmpty();
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    requireNotEmpty();
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }

    releaseAll();
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  double CompositeShape::getArea() const
  {
    return getTotalArea(shapes_, size_);
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    return getTotalFrameRect(shapes_, size_);
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }

  bool CompositeShape::contains(const Shape* shape) const noexcept
  {
    return std::find(shapes_, shapes_ + size_, shape) != shapes_ + size_;
  }

  void CompositeShape::checkIndex(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape: index is out of range");
    }
  }

  void CompositeShape::checkPosition(std::size_t pos) const
  {
    if (pos > size_)
    {
      throw std::out_of_range("CompositeShape: position is out of range");
    }
  }

  void CompositeShape::requireNotEmpty() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("CompositeShape: composite is empty");
    }
  }

  void CompositeShape::insertRaw(std::size_t pos, Shape* const* items, std::size_t count)
  {
    if (count == 0)
    {
      return;
    }

    Shape** const fresh = new Shape*[size_ + count];

    std::copy(shapes_, shapes_ + pos, fresh);
    std::copy(items, items + count, fresh + pos);
    std::copy(shapes_ + pos, shapes_ + size_, fresh + pos + count);

    delete[] shapes_;
    shapes_ = fresh;
    size_ += count;
  }

  void CompositeShape::releaseAll() noexcept
  {
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  void CompositeShape::addShape(std::size_t pos, Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("CompositeShape: null shape");
    }

    checkPosition(pos);

    if (contains(shape))
    {
      throw std::invalid_argument("CompositeShape: shape is already owned by this composite");
    }

    insertRaw(pos, &shape, 1);
  }

  std::size_t CompositeShape::mergeShape(std::size_t pos, Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("CompositeShape: null shape");
    }

    checkPosition(pos);

    if (contains(shape))
    {
      return 1;
    }

    insertRaw(pos, &shape, 1);
    return 0;
  }

  std::size_t CompositeShape::addCopies(std::size_t pos, const CompositeShape& other, bool skip_known)
  {
    checkPosition(pos);

    std::size_t take = 0;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      if (!(skip_known && contains(other.shapes_[i])))
      {
        ++take;
      }
    }

    const std::size_t skipped = other.size_ - take;
    if (take == 0)
    {
      return skipped;
    }

    Shape** const copies = new Shape*[take];
    std::size_t made = 0;

    try
    {
      for (std::size_t i = 0; i < other.size_; ++i)
      {
        if (!(skip_known && contains(other.shapes_[i])))
        {
          copies[made] = other.shapes_[i]->clone();
          ++made;
        }
      }

      insertRaw(pos, copies, take);
    }
    catch (...)
    {
      while (made > 0)
      {
        --made;
        delete copies[made];
      }
      delete[] copies;
      throw;
    }

    delete[] copies;
    return skipped;
  }

  std::size_t CompositeShape::addMoved(std::size_t pos, CompositeShape& other, bool merging)
  {
    checkPosition(pos);

    if (&other == this)
    {
      if (merging)
      {
        return size_;
      }
      throw std::invalid_argument("CompositeShape: cannot move the shapes of a composite into itself");
    }

    insertRaw(pos, other.shapes_, other.size_);
    other.releaseAll();
    return 0;
  }

  std::size_t CompositeShape::removeDuplicateAddresses() noexcept
  {
    std::size_t kept = 0;

    for (std::size_t i = 0; i < size_; ++i)
    {
      if (std::find(shapes_, shapes_ + kept, shapes_[i]) == shapes_ + kept)
      {
        shapes_[kept] = shapes_[i];
        ++kept;
      }
    }

    const std::size_t removed = size_ - kept;
    size_ = kept;
    return removed;
  }
}
