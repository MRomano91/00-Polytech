#include "census.hpp"

int census::built_         = 0;
int census::copied_        = 0;
int census::moved_         = 0;
int census::copy_assigned_ = 0;
int census::move_assigned_ = 0;
int census::destroyed_     = 0;


// ---------------------------------- special member functions ---------------------------------
// 1.1
census::census() noexcept { built_ = built_ + 1; }
census::census(census const&) noexcept { copied_ = copied_ + 1; }
census::census(census&&) noexcept { moved_ = moved_ + 1; }
census& census::operator=(census const&) noexcept
{
  copy_assigned_ = copy_assigned_ + 1;
  return *this;
}
census& census::operator=(census&&) noexcept
{
  move_assigned_ = move_assigned_ + 1;
  return *this;
}
census::~census() { destroyed_ =destroyed_ + 1; }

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
