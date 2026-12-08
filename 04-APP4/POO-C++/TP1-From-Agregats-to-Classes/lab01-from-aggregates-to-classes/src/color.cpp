#include "color.hpp"

#include <cassert>

namespace
{
  // GIVEN. The value of one hexadecimal digit, or -1 for any other character.
  int hex_value(char c)
  {
    if (c >= '0' && c <= '9') { return c - '0'; }
    if (c >= 'a' && c <= 'f') { return c - 'a' + 10; }
    if (c >= 'A' && c <= 'F') { return c - 'A' + 10; }
    return -1;
  }

  // TO WRITE. Bring an int back inside 0..255, by saturation.
  std::uint8_t saturate(int v)
  {
    return static_cast<std::uint8_t>(v);
  }
}

color::color(int, int, int)
{
  // TO WRITE. Name the three parameters, and initialise the three
  // components from them through saturate.
}

color::color(std::string_view hex)
{
  // TO WRITE. Assert that the string is a color, then read its six digits
  // through hex_value. The three components stay at their default value until
  // you set them, so an object that leaves this constructor is black rather
  // than undefined.
  (void)hex;
}

int color::red()   const { return red_;   }
int color::green() const { return green_; }
int color::blue()  const { return blue_;  }

std::string color::to_hex() const
{
  return "#000000";
}

color mix(color const& a, color const& b, double t)
{
  (void)b; (void)t;
  return a;
}
