#include "color.hpp"
#include "shape.hpp"

#include <cmath>
#include <iostream>
#include <memory>
#include <numbers>
#include <string>
#include <vector>

static int failures = 0;

static void check(bool condition, char const* what)
{
  if (!condition) { std::cerr << "FAILED: " << what << '\n'; ++failures; }
}

// Areas are doubles: they are compared to within a tolerance, never with ==.
static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

int main()
{
  // ------------------------------------------------------------------ given

  {
    // Nothing has been built, so nothing is alive. The baseline the rest of
    // the checks are read against.
    check(shape::alive() == 0, "no shape exists before any is built");

    // shape is abstract: this line does not compile, and that is the answer to
    // the question on `= 0`.
    //
    //   shape s({0.0, 0.0});
  }

  // --------------------------------------------------------------- to write

/**c*/
  {
    circle const c({0.0, 0.0}, 2.0);

    check(near(c.area(), std::numbers::pi * 4.0),     "the area of a circle");
    check(near(c.perimeter(), 4.0 * std::numbers::pi), "the perimeter of a circle");
    check(c.title() == "a circle",                     "a circle says what it is");
  }

  {
    square const s({0.0, 0.0}, 3.0);

    check(near(s.area(), 9.0),       "the area of a square");
    check(near(s.perimeter(), 12.0), "the perimeter of a square");
  }

  {
    triangle const t({0.0, 0.0}, 2.0);

    // The one of the three that cannot be guessed. Four times the area of a
    // unit equilateral triangle, which is sqrt(3)/4.
    check(near(t.area(), std::sqrt(3.0)), "the area of an equilateral triangle");
    check(near(t.perimeter(), 6.0),       "the perimeter of a triangle");
  }

  {
    // The check that carries the lab. One loop, three kinds, one target, and
    // the base class never learns which is which.
    std::vector<std::unique_ptr<shape>> kinds;
    kinds.push_back(std::make_unique<circle>(point{0.0, 0.0}, 1.0));
    kinds.push_back(std::make_unique<square>(point{0.0, 0.0}, 1.0));
    kinds.push_back(std::make_unique<triangle>(point{0.0, 0.0}, 1.0));

    check(shape::alive() == 3, "three shapes are alive");

    for (auto const& one : kinds) { one->scale_to_area(100.0); }

    for (auto const& one : kinds)
    {
      check(near(one->area(), 100.0), "every kind reaches the area it was asked for");
    }

    // And they got there at different sizes, which is the whole reason the
    // work had to be virtual.
    auto const& disc = static_cast<circle const&>(*kinds[0]);
    auto const& box  = static_cast<square const&>(*kinds[1]);

    check(near(disc.radius(), std::sqrt(100.0 / std::numbers::pi)), "the circle by its radius");
    check(near(box.side(), 10.0),                                   "the square by its side");
  }

  check(shape::alive() == 0, "and none of them survived the vector");

  {
    // Destroying through the base. Without a virtual destructor the derived
    // destructor does not run; the counter stays right, the sanitizer shows it.
    std::unique_ptr<shape> const one = std::make_unique<triangle>(point{0.0, 0.0}, 1.0);
    check(shape::alive() == 1, "one triangle, held by its base");
  }

  check(shape::alive() == 0, "deleting through the base ran the right destructor");

  {
    // The outline is the shape's own business, and each writes a different tag.
    color const red{255, 0, 0};

    check(circle({0.0, 0.0}, 1.0).outline(red).find("<circle") == 0,  "a circle writes a circle");
    check(square({0.0, 0.0}, 1.0).outline(red).find("<rect") == 0,    "a square writes a rect");
    check(triangle({0.0, 0.0}, 1.0).outline(red).find("<polygon") == 0, "a triangle writes a polygon");

    check(circle({0.0, 0.0}, 1.0).outline(red).find("#ff0000") != std::string::npos,
          "and the color reaches the tag");
  }
/*c**/
/**s*
  {
    // The checks the questions ask for go here. `near` above compares two
    // areas or two lengths to within a tolerance, never with ==.
    check(near(1.0, 1.0), "near agrees with itself");
  }
*s**/

  // ------------------------------------------------------------------ part 4

/**c*/
  // The extra bytes are the pointer to the virtual table.
  std::cout << "sizeof(circle): " << sizeof(circle)
            << ", its fields: " << sizeof(point) + sizeof(double) << '\n';
/*c**/

  if (failures == 0) { std::cout << "all checks passed\n"; }

  return failures == 0 ? 0 : 1;
}
