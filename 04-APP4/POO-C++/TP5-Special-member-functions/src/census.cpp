#include "census.hpp"

int census::built_         = 0;
int census::copied_        = 0;
int census::moved_         = 0;
int census::copy_assigned_ = 0;
int census::move_assigned_ = 0;
int census::destroyed_     = 0;

// TO WRITE. The six, one counter each. Watch the return types: the two
// assignments give back a reference to the object assigned to, and the four
// others give back nothing.
census::census() noexcept {}
census::census(census const&) noexcept {}
census::census(census&&) noexcept {}
census& census::operator=(census const&) noexcept { return *this; }
census& census::operator=(census&&) noexcept { return *this; }
census::~census() {}

void census::reset()
{
  built_ = copied_ = moved_ = copy_assigned_ = move_assigned_ = destroyed_ = 0;
}

int census::built()         { return built_;         }
int census::copied()        { return copied_;        }
int census::moved()         { return moved_;         }
int census::copy_assigned() { return copy_assigned_; }
int census::move_assigned() { return move_assigned_; }
int census::destroyed()     { return destroyed_;     }

std::string census::report()
{
  return "built "         + std::to_string(built_) +
         ", copied "      + std::to_string(copied_) +
         ", moved "       + std::to_string(moved_) +
         ", copy= "       + std::to_string(copy_assigned_) +
         ", move= "       + std::to_string(move_assigned_) +
         ", destroyed "   + std::to_string(destroyed_);
}
