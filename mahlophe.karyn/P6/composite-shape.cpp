#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>

mahlophe::CompositeShape::CompositeShape():
  size_(0),
  shapes_(nullptr)
{}

mahlophe::CompositeShape::CompositeShape(const CompositeShape &other):
  size_(other.size_),
  shapes_(other.size_ > 0 ? new Shape *[other.size_] : nullptr)
{
  std::size_t copied = 0;
  try {
    for (; copied < size_; ++copied) {
      shapes_[copied] = other.shapes_[copied]->clone();
    }
  } catch (...) {
    for (std::size_t i = 0; i < copied; ++i) {
      delete shapes_[i];
    }
    delete[] shapes_;
    throw;
  }
}

mahlophe::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  size_(other.size_),
  shapes_(other.shapes_)
{
  other.size_ = 0;
  other.shapes_ = nullptr;
}

mahlophe::CompositeShape::~CompositeShape()
{
  clear();
}

mahlophe::CompositeShape &mahlophe::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other) {
    Shape **const new_shapes = other.size_ > 0 ? new Shape *[other.size_] : nullptr;
    std::size_t copied = 0;
    try {
      for (; copied < other.size_; ++copied) {
        new_shapes[copied] = other.shapes_[copied]->clone();
      }
    } catch (...) {
      for (std::size_t i = 0; i < copied; ++i) {
        delete new_shapes[i];
      }
      delete[] new_shapes;
      throw;
    }
    clear();
    shapes_ = new_shapes;
    size_ = other.size_;
  }
  return *this;
}

mahlophe::CompositeShape &mahlophe::CompositeShape::operator=(CompositeShape &&other) noexcept
{
  if (this != &other) {
    clear();
    size_ = other.size_;
    shapes_ = other.shapes_;
    other.size_ = 0;
    other.shapes_ = nullptr;
  }
  return *this;
}

void mahlophe::CompositeShape::preappend(const Shape &shape)
{
  add(0, shape);
}

void mahlophe::CompositeShape::append(const Shape &shape)
{
  add(size_, shape);
}

void mahlophe::CompositeShape::add(std::size_t index, const Shape &shape)
{
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  Shape **const new_shapes = new Shape *[size_ + 1];
  Shape *cloned = nullptr;
  try {
    cloned = shape.clone();
  } catch (...) {
    delete[] new_shapes;
    throw;
  }
  for (std::size_t i = 0; i < index; ++i) {
    new_shapes[i] = shapes_[i];
  }
  new_shapes[index] = cloned;
  for (std::size_t i = index; i < size_; ++i) {
    new_shapes[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

mahlophe::Shape &mahlophe::CompositeShape::first()
{
  return at(0);
}

const mahlophe::Shape &mahlophe::CompositeShape::first() const
{
  return at(0);
}

mahlophe::Shape &mahlophe::CompositeShape::last()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return at(size_ - 1);
}

const mahlophe::Shape &mahlophe::CompositeShape::last() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return at(size_ - 1);
}

mahlophe::Shape &mahlophe::CompositeShape::at(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

const mahlophe::Shape &mahlophe::CompositeShape::at(std::size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

mahlophe::Shape &mahlophe::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const mahlophe::Shape &mahlophe::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void mahlophe::CompositeShape::remove(std::size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  delete shapes_[index];
  if (size_ == 1) {
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
    return;
  }
  Shape **const new_shapes = new Shape *[size_ - 1];
  for (std::size_t i = 0; i < index; ++i) {
    new_shapes[i] = shapes_[i];
  }
  for (std::size_t i = index + 1; i < size_; ++i) {
    new_shapes[i - 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  --size_;
}

void mahlophe::CompositeShape::dropFirst()
{
  remove(0);
}

void mahlophe::CompositeShape::dropLast()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void mahlophe::CompositeShape::clear() noexcept
{
  for (std::size_t i = 0; i < size_; ++i) {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

std::size_t mahlophe::CompositeShape::size() const noexcept
{
  return size_;
}

bool mahlophe::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
