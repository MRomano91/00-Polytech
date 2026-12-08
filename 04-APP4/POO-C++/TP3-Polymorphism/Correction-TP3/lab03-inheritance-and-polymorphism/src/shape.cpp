#include "shape.hpp"

#include <cmath>
#include <iomanip>
#include <numbers>
#include <sstream>

int shape::alive_ = 0;

namespace
{
  // GIVEN. A compact decimal, so the file stays readable.
  std::string number(double v)
  {
    std::ostringstream text;
    text << std::setprecision(5) << v;
    return text.str();
  }
}

shape::shape(point centre) : centre_(centre) { ++alive_; }

shape::~shape() { --alive_; }

point shape::centre() const { return centre_; }

void shape::translate(point delta) { centre_ = translated(centre_, delta.x, delta.y); }

int shape::alive() { return alive_; }

std::string shape::title() const { return "a shape"; }

void shape::scale_to_area(double target)
{
/**c*/
  // Areas go as the square of a length, so the factor is the square root of
  // the ratio. Nothing here knows which kind of shape it is scaling, and
  // nothing has to: area and scale are the two questions it asks.
  double const current = area();
  if (current <= 0.0) { return; }

  scale(std::sqrt(target / current));
/*c**/
/**s*
  // TO WRITE. One line of arithmetic and two virtual calls. Written once
  // here, it must work unchanged for the three kinds below.
  (void)target;
*s**/
}

// ------------------------------------------------------------------- circle

circle::circle(point centre, double radius) : shape(centre), radius_(radius) {}

double circle::radius() const { return radius_; }

std::string circle::title() const { return "a circle"; }

double circle::area() const
{
/**c*/
  return std::numbers::pi * radius_ * radius_;
/*c**/
/**s*
  // TO WRITE.
  return 0.0;
*s**/
}

double circle::perimeter() const
{
/**c*/
  return 2.0 * std::numbers::pi * radius_;
/*c**/
/**s*
  // TO WRITE.
  return 0.0;
*s**/
}

void circle::scale(double factor)
{
/**c*/
  radius_ *= factor;
/*c**/
/**s*
  // TO WRITE.
  (void)factor;
*s**/
}

std::string circle::outline(color const& fill) const
{
/**c*/
  return "<circle cx=\"" + number(centre_.x) + "\" cy=\"" + number(centre_.y) +
         "\" r=\"" + number(radius_) + "\" fill=\"" + fill.to_hex() + "\"/>";
/*c**/
/**s*
  // TO WRITE. `number` above writes a coordinate the way the file expects it.
  (void)fill;
  (void)number;
  return "";
*s**/
}

// ------------------------------------------------------------------- square

square::square(point centre, double side) : shape(centre), side_(side) {}

double square::side() const { return side_; }

std::string square::title() const { return "a square"; }

double square::area() const
{
/**c*/
  return side_ * side_;
/*c**/
/**s*
  // TO WRITE.
  return 0.0;
*s**/
}

double square::perimeter() const
{
/**c*/
  return 4.0 * side_;
/*c**/
/**s*
  // TO WRITE.
  return 0.0;
*s**/
}

void square::scale(double factor)
{
/**c*/
  side_ *= factor;
/*c**/
/**s*
  // TO WRITE.
  (void)factor;
*s**/
}

std::string square::outline(color const& fill) const
{
/**c*/
  // SVG places a rectangle by its top left corner, and the shape holds its
  // centre: half a side has to come off both coordinates.
  double const half = side_ / 2.0;

  return "<rect x=\"" + number(centre_.x - half) + "\" y=\"" + number(centre_.y - half) +
         "\" width=\"" + number(side_) + "\" height=\"" + number(side_) +
         "\" fill=\"" + fill.to_hex() + "\"/>";
/*c**/
/**s*
  // TO WRITE.
  (void)fill;
  return "";
*s**/
}

// ----------------------------------------------------------------- triangle

triangle::triangle(point centre, double side) : shape(centre), side_(side) {}

double triangle::side() const { return side_; }

std::string triangle::title() const { return "a triangle"; }

double triangle::area() const
{
/**c*/
  return std::sqrt(3.0) / 4.0 * side_ * side_;
/*c**/
/**s*
  // TO WRITE.
  return 0.0;
*s**/
}

double triangle::perimeter() const
{
/**c*/
  return 3.0 * side_;
/*c**/
/**s*
  // TO WRITE.
  return 0.0;
*s**/
}

void triangle::scale(double factor)
{
/**c*/
  side_ *= factor;
/*c**/
/**s*
  // TO WRITE.
  (void)factor;
*s**/
}

std::string triangle::outline(color const& fill) const
{
/**c*/
  // The centroid sits one third of the height above the base, so the apex is
  // two thirds of the height above it.
  double const height = std::sqrt(3.0) / 2.0 * side_;
  double const half   = side_ / 2.0;

  return "<polygon points=\"" +
         number(centre_.x) + "," + number(centre_.y - 2.0 * height / 3.0) + " " +
         number(centre_.x + half) + "," + number(centre_.y + height / 3.0) + " " +
         number(centre_.x - half) + "," + number(centre_.y + height / 3.0) +
         "\" fill=\"" + fill.to_hex() + "\"/>";
/*c**/
/**s*
  // TO WRITE.
  (void)fill;
  return "";
*s**/
}
