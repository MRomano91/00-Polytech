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


    // --------------------------------- Partie 1 ---------------------------------
    //1.2
    {
      std::cout << "\n\n===========   1.2   ===========\n\n";
      
      census::reset();

      census first;
      check(census::built() == 1, "First construction : built = 1");

      census second(first);
      check(census::copied() == 1, "Second is a copy construction : copied = 1");

      census third(std::move(second));
      check(census::moved() == 1, "Third is a move construction : moved = 1");

      first = second;
      check(census::copy_assigned() == 1, "First is assigned from Second : copy_assigned = 1");

      second = std::move(third);
      check(census::move_assigned() == 1, "First is assigned from Third : move_assigned = 1");

      check(census::destroyed() == 0, "0 object destroyed while the block exit");
      std::cout << "\n\n===============================";
    }
    // 3 objects has been cronstruted and the 3 authers has been assinged, 
    // so 3 objects should be destroyed after the exit of the block
    check(census::destroyed() == 3, "3 objects destroyed after the exit of the block");


    // --------------------------------- Partie 2 ---------------------------------
    // 2.1
    {
      std::cout << "\n\n=========== 2.1 a) ============\n\n";
      
      census::reset();
      shape::forget_clones();

      motif original("original", two_shapes());
      std::cout << "Census built: " << census::built() << std::endl;
      check(census::built() == 1, "Build sould be 1 now");

      motif copy(original);
      std::cout << "Census copied: " << census::copied() << std::endl;
      std::cout << "Shape cloned: " << shape::cloned() << std::endl;
      check(census::copied() == 1, "Copy sould be 1 now");
      check(shape::cloned() == 2, "Shape cloned sould be 2 now");

      motif moved(std::move(copy));
      std::cout << "Census moved: " << census::moved() << std::endl;
      std::cout << "Shape cloned after move: " << shape::cloned() << std::endl;
      check(census::moved() == 1, "Move sould be 1 now");
      check(shape::cloned() == 2, "Shape cloned sould still be 2");

      std::cout << "Original motif name: " << original.name() << std::endl;
      std::cout << "Moved motif name: " << moved.name() << std::endl;
      check(moved.name() == original.name(), "The moved motif shoud have kept the original name");
      check(moved.art().size() == original.art().size(), "The moved motif shoud have kept the original shapes");
      
      std::cout << "Moved motif art size: " << moved.art().size() << std::endl;
      std::cout << "Moved-from motif art size: " << copy.art().size() << std::endl;
      check(copy.art().size() == 0, "The moved-from motif shoud have 0 shape");
      std::cout << "\n\n===============================";
    }

    // 2.2
    // outputs before adding the destructor to the motif class:
    // Census built: 1
    // Census copied: 1
    // Shape cloned: 2
    // Census moved: 1
    // Shape cloned after move: 2
    // Original motif name: original
    // Moved motif name: original
    // Moved motif art size: 2
    // Moved-from motif art size: 0

    // outputs after adding the destructor to the motif class:
    // Errors while running CTest
    // Census built: 1
    // Census copied: 1
    // Shape cloned: 2
    // Census moved: 0
    // Shape cloned after move: 4
    // FAILED: Move sould be 1 now
    // FAILED: Shape cloned sould still be 2
    // Original motif name: original
    // Moved motif name: original
    // Moved motif art size: 2
    // Moved-from motif art size: 2
    // FAILED: The moved-from motif shoud have 0 shape

    // 2.3
    // outputs after adding the copy constructor to the motif class:
    // Errors while running CTest
    // Census built: 1
    // Census copied: 1
    // Shape cloned: 2
    // Census moved: 0
    // Shape cloned after move: 4
    // FAILED: Move sould be 1 now
    // FAILED: Shape cloned sould still be 2
    // Original motif name: original
    // Moved motif name: original
    // Moved motif art size: 2
    // Moved-from motif art size: 2
    // FAILED: The moved-from motif shoud have 0 shape

    // 2.1
    {
      std::cout << "\n\n=========== 2.1 b) ============\n\n";
      
      census::reset();
      int const clones_before = shape::cloned();

      motif source("source", two_shapes());
      motif target;

      target = source;
      std::cout << "Census copy-assigned: " << census::copy_assigned() << std::endl;
      std::cout << "Shape cloned: " << shape::cloned() << std::endl;
      std::cout << "Source motif name: " << source.name() << std::endl;
      std::cout << "Target motif name: " << target.name() << std::endl;
      check(census::copy_assigned() == 1, "Copy_assigned sould be 1 now");
      check(target.name() == source.name(), "Copy-assigned motif should have the source name");
      check(shape::cloned() == clones_before + 2, "Cloned sould be 4 now");

      target = std::move(source);
      std::cout << "Census move-assigned: " << census::move_assigned() << std::endl;
      std::cout << "Shape cloned after move: " << shape::cloned() << std::endl;
      check(census::move_assigned() == 1, "Move_assigned sould be 1 now");
      check(shape::cloned() == clones_before + 2, "Cloned sould still be 4");
      std::cout << "\n\n===============================";
    }

    // 2.2
    // outputs before adding the destructor to the motif class:
    // Census copy-assigned: 1
    // Shape cloned: 4
    // Source motif name: source
    // Target motif name: source
    // Census move-assigned: 1
    // Shape cloned after move: 4

    // outputs after adding the destructor to the motif class:
    // Census copy-assigned: 1
    // Shape cloned: 6
    // Source motif name: source
    // Target motif name: source
    // Census move-assigned: 0
    // Shape cloned after move: 8
    // FAILED: Move_assigned sould be 1 now
    // FAILED: Cloned sould still be 4

    // 2.3
    // outputs after adding the copy constructor to the motif class:
    // Census copy-assigned: 1
    // Shape cloned: 6
    // Source motif name: source
    // Target motif name: source
    // Census move-assigned: 0
    // Shape cloned after move: 8
    // FAILED: Move_assigned sould be 1 now
    // FAILED: Cloned sould still be 4

    // 2.4
    // outputs after adding the move constructor to the motif class:
    // Compiling Errors :
    // - 'motif::motif(const motif &)' : la fonction a été supprimée implicitement, car 'motif' a un constructeur de déplacement défini par l'utilisateur
    // - 'motif::motif(const motif &)' : la fonction a été supprimée implicitement, car 'motif' a un constructeur de déplacement défini par l'utilisateur
    // - 'motif &motif::operator =(const motif &)' : la fonction a été supprimée implicitement, car 'motif' a un constructeur de déplacement défini par l'utilisateur
    // - 'motif &motif::operator =(const motif &)' : la fonction a été supprimée implicitement, car 'motif' a un constructeur de déplacement défini par l'utilisateur

    // Règle : Rule of Five : 
    // Si vous définissez au moins un des cinq fonctions membres spéciales vous devez définir tous les cinq.: 
    // - un constructeur de déplacement
    // - le constructeur de copie
    // - l'affectateur par copie
    // - l'affectateur par déplacement
    // - le destructeur

    // 3.3
    {
      std::cout << "\n\n===========   3.3   ===========\n\n";
      census::reset();
      shape::forget_clones();

      std::vector<motif> motifs;
      for (int i = 0; i < 8; ++i)
      {
        motifs.push_back(motif("Motif " + std::to_string(i), two_shapes()));
      }
      std::cout << "Census copied: " << census::copied() << std::endl;
      std::cout << "Census moved: " << census::moved() << std::endl;
      std::cout << "Shape cloned: " << shape::cloned() << std::endl;
      check(census::copied() == 0, "Copy should be 0");
      check(census::moved() > 0, "Move should not be  0");
      check(shape::cloned() == 0, "Clone should be 0");
      std::cout << "\n\n===============================" << std::endl;
    }
    // 4.2
    // circle one{point{0.0, 0.0}, 1.0};
    // circle moved = std::move(one);
    
    // Compiling Errors :
    // - error C2280: 'circle::circle(const circle &)' : tentative de référencement d'une fonction supprimée builds
    
    // the drawing those of 2.1 and 3.3 start from.
    motif const first("one", two_shapes());
    check(first.art().size() == 2, "the sample motif holds two shapes");
  }

  if (failures == 0) { std::cout << "all checks passed\n"; }

  return failures == 0 ? 0 : 1;
}
