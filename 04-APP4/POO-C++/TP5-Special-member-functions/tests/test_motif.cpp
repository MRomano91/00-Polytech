#include "census.hpp"
#include "drawing.hpp"
#include "motif.hpp"
#include "shape.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

static int failures = 0;

static void check(bool condition, char const* what)
{
  if (!condition) { std::cerr << "FAILED: " << what << '\n'; ++failures; }
}

static drawing two_shapes()
{
  drawing one;
  one.add(std::make_unique<circle>(point{0.0, 0.0}, 1.0));
  one.add(std::make_unique<square>(point{0.0, 0.0}, 2.0));
  return one;
}

int main()
{
  // --------------------------------------------------------------- to write

  {
    // The checks of questions 1.2, 2.1 and 3.3 go here, and `two_shapes` above
    // builds the drawing those of 2.1 and 3.3 start from.
    motif const first("one", two_shapes());
    check(first.art().size() == 2, "the sample motif holds two shapes");
  }

  if (failures == 0) { std::cout << "all checks passed\n"; }

  return failures == 0 ? 0 : 1;
}
