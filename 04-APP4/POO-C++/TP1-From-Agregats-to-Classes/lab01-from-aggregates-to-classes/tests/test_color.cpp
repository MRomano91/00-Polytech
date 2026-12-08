#include "aggregate.hpp"
#include "color.hpp"
#include "geometry.hpp"

#include <cmath>
#include <iostream>
#include <string>

static int failures = 0;

static void check(bool condition, char const* what)
{
  if (!condition) { std::cerr << "FAILED: " << what << '\n'; ++failures; }
}

int main()
{
  // ------------------------------------------------------------------ given

  {
    point const a{3.0, 4.0};
    point const b = translated(a, -3.0, -4.0);

    check(b.x == 0.0 && b.y == 0.0,                                 "translating a point");
    check(distance(a, b) == 5.0,                                    "the distance between two points");
    check(scaled(a, 2.0).x == 6.0,                                  "scaling a point");
    check(midpoint(a,b).x == 1.5 && midpoint(b,a).y == 2.0,         "Finding midpoint between a and b");
    check(a.translated(-4.0, -4.0).x == translated(a,-4.0, -4.0).x, "translating a point using member function");
  }


  {
    // The aggregate is right on a value that is in range.
    check(before::to_hex({255, 128, 0}) == "#ff8000",  "the aggregate on a color");
    //check(before::to_hex("red") == "#000000",        "Test chain color");
    check(before::to_hex({-10, 0, 0}) == "#000000",    "Test out-of-range color");
    check(before::to_hex({300, 0, 0}) == "#ff0000",    "Test out-of-range color");
    //2.1 : Les deux derniers tests echouent
    
    // And produces something that is not a color on a value that is not one.
    // Neither line refuses anything: both compile and both run.
    check(before::to_hex({300, 40, 0}).size() != 7,
          "the aggregate lets a component out of range through");

    check(before::to_hex(before::mix({0, 0, 0}, {255, 255, 255}, 2.0)).size() != 7,
          "the aggregate lets an out-of-range interpolation through");
  }

  // --------------------------------------------------------------- to write


  if (failures == 0) { std::cout << "all checks passed\n"; }

  return failures == 0 ? 0 : 1;
}
