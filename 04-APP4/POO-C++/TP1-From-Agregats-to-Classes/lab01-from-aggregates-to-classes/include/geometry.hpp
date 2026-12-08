#pragma once

#include <cmath>
#include <type_traits>

// GIVEN, except midpoint and the member translated, which part 1 asks you to
// write.
//
// A point of the drawing plane. Two coordinates, and no invariant: every pair
// of doubles is a point, so there is nothing for a constructor to guarantee.

struct point
{
  // 1.3 point aurait à protéger l'invariant de ses coordonnées
  double x = 0.0;
  double y = 0.0;

  // TO WRITE. translated, a second time, as a member function.
  const point translated(double dx, double dy) const {return {x + dx, y + dy}; }
  /* 1.2
  La version membre translated apporte une syntaxe plus élégante pour le chaînage :
  point.translated(3, 4).translated(5, 6) au lieu de translated(translated(point, 3, 4), 5, 6)
  Meilleure lisibilité et clarté sémantique ("appliquer une transformation à ce point")
  La fonction libre persiste car elle n'accède à rien d'inaccessible de l'extérieur
  */
};

// Only a declared constructor, a private or protected field, a virtual
// function, or a non-public or virtual base would end the aggregate; a member
// function does not.
static_assert(std::is_aggregate_v<point>);

// These are free functions, and not members, because they need nothing that an
// outside caller could not reach: the two fields are public. A member would buy
// no access and would enlarge the type for nothing.

inline point translated(point p, double dx, double dy) { return {p.x + dx, p.y + dy}; }

inline point scaled(point p, double k) { return {p.x * k, p.y * k}; }

inline double distance(point a, point b)
{
  double const dx = a.x - b.x;
  double const dy = a.y - b.y;
  return std::sqrt(dx * dx + dy * dy);
}

// TO WRITE. midpoint, the middle of the segment between two points.
inline point midpoint(point p1, point p2){return {(p1.x + p2.x)/2 , (p1.y + p2.y)/2}; }