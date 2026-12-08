#include "canvas.hpp"
#include "census.hpp"
#include "color.hpp"
#include "drawing.hpp"
#include "geometry.hpp"
#include "motif.hpp"
#include "shape.hpp"

#include <cmath>
#include <fstream>
#include <iostream>
#include <memory>
#include <numbers>
#include <string>
#include <utility>
#include <vector>

namespace
{
  int const    SIDE = 7;
  double const STEP = 118.0;

  // GIVEN. Seven shapes: one in the middle and a ring of six around it, the
  // three kinds taken in turn. Drawn about the origin, and placed later.
  drawing rosette()
  {
    drawing one;

    one.add(std::make_unique<circle>(point{0.0, 0.0}, 16.0));

    for (int i = 0; i < 6; ++i)
    {
      double const angle = 2.0 * std::numbers::pi * i / 6.0;
      point  const where{40.0 * std::cos(angle), 40.0 * std::sin(angle)};

      std::unique_ptr<shape> made;
      switch (i % 3)
      {
        case 0:  made = std::make_unique<circle>(where, 10.0);   break;
        case 1:  made = std::make_unique<square>(where, 10.0);   break;
        default: made = std::make_unique<triangle>(where, 10.0); break;
      }

      made->scale_to_area(620.0);
      one.add(std::move(made));
    }

    return one;
  }

  // GIVEN. Where cell (row, column) sits, in a grid centred on the sheet.
  point cell_at(int row, int column, point centre)
  {
    double const offset = (SIDE - 1) / 2.0;

    return translated(centre, (column - offset) * STEP, (row - offset) * STEP);
  }

  // GIVEN. A cell shrinks as it moves away from the middle of the quilt.
  double weight_at(int row, int column)
  {
    double const offset = (SIDE - 1) / 2.0;
    double const far    = std::hypot(row - offset, column - offset) / offset;

    return 0.58 + 0.42 * std::cos(std::numbers::pi * far / 2.0);
  }
}

static void run()
{
  int const width  = 900;
  int const height = 900;

  point const centre{width / 2.0, height / 2.0};

  motif const base("rosette", rosette());

  // --------------------------------------------------- what the six cost

  census::reset();
  shape::forget_clones();

  std::vector<motif> quilt;

  //    TO WRITE. Fill the quilt: one copy of the base per cell, brought to
  //    its weight, moved to its place, and handed to the vector. The middle cell
  //    is placed here to show the three functions the loop needs.

  // motif middle = base;

  // middle.art().scale_all(weight_at(SIDE / 2, SIDE / 2));
  // middle.art().translate_all(cell_at(SIDE / 2, SIDE / 2, centre));

  // quilt.push_back(std::move(middle));
  
  //3.3
  //outputs : 
  // filling the quilt: built 0, copied 49, moved 176, copy= 0, move= 0, destroyed 176 and 343 shapes cloned for 49 cells
  // drawn 343 shapes over 49 cells
  quilt.reserve(SIDE * SIDE);

  // 3.1
  for (int i = 0; i < SIDE; i = i + 1)
  {
    for (int j = 0; j < SIDE; j = j + 1)
    {
      motif cell = base;
      cell.art().scale_all(weight_at(i, j));
      cell.art().translate_all(cell_at(i, j, centre));
      quilt.push_back(std::move(cell));
      // output : 
      // filling the quilt: built 0, copied 49, moved 49, copy= 0, move= 0, destroyed 49 and 343 shapes cloned for 49 cells
      // drawn 343 shapes over 49 cells

      // 3.2
      // quilt.push_back(cell);
      // output :
      // filling the quilt: built 0, copied 98, moved 0, copy= 0, move= 0, destroyed 49 and 686 shapes cloned for 49 cells
      // drawn 343 shapes over 49 cells
    }
  }
  // Les 49 copies viennent de motif cell = base, une par cellule (SIDE = 7, 7 x 7 = 49). 
  // Les 49 déplacements viennent de push_back(std::move(cell)), un par cellule egalement. 
  // La réservation évite des déplacements supplémentaires lors des réallocations pour les vector<>
  // Chaque copie clone aussi les 7 formes de base, soit 7 x 49 =343 clonages au total.

  std::cout << "filling the quilt: " << census::report() << '\n';
  std::cout << "  and " << shape::cloned() << " shapes cloned for "
            << quilt.size() << " cells\n";

  // ------------------------------------------------------------ the drawing

  {
    std::ofstream file(std::string(OUT_DIR) + "/quilt.svg");
    canvas sheet(file, width, height);

    for (std::size_t i = 0; i < quilt.size(); ++i)
    {
      double const t = quilt.empty() ? 0.0
                     : static_cast<double>(i) / static_cast<double>(quilt.size() - 1);

      quilt[i].art().draw_into(sheet, mix(color{"#ff5c33"}, color{"#3aa2e2"}, t),
                                      mix(color{"#ffd166"}, color{"#8f6cf0"}, t));
    }

    std::cout << "drawn " << sheet.strokes() << " shapes over "
              << quilt.size() << " cells\n";
  }

  quilt.clear();
}

int main()
{
  run();

  std::cout << "shapes alive at the end: " << shape::alive() << '\n';
  std::cout << "written: " << OUT_DIR << "/quilt.svg\n";

  return 0;
}
