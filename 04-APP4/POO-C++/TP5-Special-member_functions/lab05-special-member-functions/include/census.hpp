#pragma once

#include <string>

// THE INSTRUMENT.
//
// A member whose only job is to say which of the six special member functions
// ran. Put one inside a class and every generated operation of that class goes
// through the matching one here, without the class itself being touched.
//
// That is what makes this lab a measurement rather than a claim: the rule of
// zero cannot be observed on a class that had to declare the six in order to
// be observed.

class census
{
  public:
    census() noexcept;
    census(census const& other) noexcept;
    census(census&& other) noexcept;
    census& operator=(census const& other) noexcept;
    census& operator=(census&& other) noexcept;
    ~census();

    static void reset();

    static int built();
    static int copied();
    static int moved();
    static int copy_assigned();
    static int move_assigned();
    static int destroyed();

    // Six numbers on one line, in the order the six functions are usually
    // listed.
    static std::string report();

  private:
    static int built_;
    static int copied_;
    static int moved_;
    static int copy_assigned_;
    static int move_assigned_;
    static int destroyed_;
};
