#include "drawing.hpp"

#include <utility>

// 1.1 : Constructeur de copie.
// TO WRITE. One loop. The vector cannot copy its elements, so
// something else has to say what a copy of a shape is.
drawing::drawing(drawing const& other) : shapes_{other.shapes_} {}

drawing::drawing(drawing&& other) noexcept
{
  // TO WRITE. The vector moves. Nothing here builds a shape.
  (void)other;
}

drawing& drawing::operator=(drawing const& other)
{
  // TO WRITE.
  (void)other;
  return *this;
}

drawing& drawing::operator=(drawing&& other) noexcept
{
  // TO WRITE.
  (void)other;
  return *this;
}

void drawing::add(std::unique_ptr<shape> what) { shapes_.push_back(std::move(what)); }

std::size_t drawing::size() const { return shapes_.size(); }

double drawing::total_area() const
{
  double total = 0.0;
  for (auto const& one : shapes_) { total += one->area(); }
  return total;
}

void drawing::scale_all(double factor)
{
  for (auto const& one : shapes_) { one->scale(factor); }
}

void drawing::translate_all(point delta)
{
  for (auto const& one : shapes_) { one->translate(delta); }
}

void drawing::draw_into(canvas& sheet, color const& from, color const& to) const
{
  if (shapes_.empty()) { return; }

  for (std::size_t i = 0; i < shapes_.size(); ++i)
  {
    double const t = shapes_.size() == 1
                   ? 0.0
                   : static_cast<double>(i) / static_cast<double>(shapes_.size() - 1);

    sheet.draw(*shapes_[i], mix(from, to, t));
  }
}
