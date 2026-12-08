#include "motif.hpp"

#include <utility>

// 1.3 
motif::motif(std::string name, drawing art) : name_(std::move(name)), art_(std::move(art)) {}

std::string const& motif::name() const { return name_; }

drawing const& motif::art() const { return art_; }
drawing&       motif::art()       { return art_; }
