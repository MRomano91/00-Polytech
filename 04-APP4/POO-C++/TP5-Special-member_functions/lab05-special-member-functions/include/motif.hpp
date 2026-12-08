#pragma once

#include "census.hpp"
#include "drawing.hpp"

#include <string>

// THE RULE OF ZERO.
//
// A motif is a name and a drawing. It owns nothing that a raw pointer, a file
// handle or a lock would make it responsible for: every one of its members
// already knows how to copy itself, move itself and destroy itself.
//
// So it declares none of the five. Not the destructor, not the copy, not the
// move. The compiler writes all of them, each one calling the matching
// operation on each member in turn -- which is exactly what a hand-written
// version would have done, and cannot get out of step with the members.
//
// The default constructor is the exception, and the reason is the two-argument
// one below: a constructor written by hand removes the generated default, and
// = default puts it back. It suppresses nothing.
//
// The census member is there to make that visible: every generated operation
// of motif goes through the matching one of census, and gets counted.
//
// Part 2 declares one of the six, and measures what the other five become.

class motif
{
  public:
    motif() = default;
    motif(std::string name, drawing art);
    // 2.2
    // ~motif() = default;

    // 2.3
    // motif(motif const&) = default;
    
    // 2.4
    // motif(motif&&) = default;*

    // 4.1
    // ~motif() = default;
    // motif(motif const&) = default;
    // motif(motif&&) = default;
    // motif& operator=(motif const&) = default;
    // motif& operator=(motif&&) = default;

    //outputs : 
    // filling the quilt: built 0, copied 49, moved 49, copy= 0, move= 0, destroyed 49 and 343 shapes cloned for 49 cells
    // drawn 343 shapes over 49 cells

    // Réponse : 
    // "drawing" ne suit pas la règle de zéro, car ses formes sont stockés dans des "unique_ptr" : 
    // il faut définir la copie pour cloner les formes et le déplacement pour transférer leur propriété. 
    // Cependant, "motif" peut déléguer ces opérations à ses membres avec "= default", sans écrire 
    // leur logique lui-même. Mais déclarer ces fonctions avec "= default" signifie que "motif"
    // n'applique pas complètement la règle de zéro.
    

    std::string const& name() const;

    drawing const& art() const;
    drawing&       art();

  private:
    std::string name_;
    drawing     art_;
    census      log_;
};
