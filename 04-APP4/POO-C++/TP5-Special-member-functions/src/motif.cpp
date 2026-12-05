#include "motif.hpp"

#include <utility>

motif::motif(std::string name, drawing art) : name_(name), art_(art)
{
  // TO WRITE. This copies both parameters into the members. Two moves
  // are enough.
}

std::string const& motif::name() const { return name_; }

drawing const& motif::art() const { return art_; }
drawing&       motif::art()       { return art_; }
