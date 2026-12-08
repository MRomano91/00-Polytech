#include "drawing.hpp"
#include "shape.hpp"

#include <cmath>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>

static int failures = 0;

static void check(bool condition, char const* what)
{
  if (!condition) { std::cerr << "FAILED: " << what << '\n'; ++failures; }
}

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

// Three shapes, one of each kind, at a known total area.
static drawing sample()
{
  drawing one;
  one.add(std::make_unique<circle>(point{0.0, 0.0}, 1.0));
  one.add(std::make_unique<square>(point{0.0, 0.0}, 2.0));
  one.add(std::make_unique<triangle>(point{0.0, 0.0}, 3.0));
  return one;
}

int main()
{
  // --------------------------------------------------------------- to write

  {
    // The checks the questions ask for go here, in blocks of their own. `sample`
    // above builds a drawing of three shapes, and `near` compares two areas.
    drawing const first = sample();
    check(first.size() == 3, "the sample holds three shapes");
    check(near(first.total_area(), sample().total_area()), "and two samples have the same area");
  }

  if (failures == 0) { std::cout << "all checks passed\n"; }

  return failures == 0 ? 0 : 1;
}
