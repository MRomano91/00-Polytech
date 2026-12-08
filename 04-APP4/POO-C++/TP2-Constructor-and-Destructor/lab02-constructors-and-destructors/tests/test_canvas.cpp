#include "canvas.hpp"
#include "color.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

static int failures = 0;

static void check(bool condition, char const* what)
{
  if (!condition) { std::cerr << "FAILED: " << what << '\n'; ++failures; }
}

// Whether one string appears before another. Both have to be there for the
// answer to mean anything, which is why the absent case counts as false.
static bool before(std::string const& text, char const* first, char const* second)
{
  std::size_t const a = text.find(first);
  std::size_t const b = text.find(second);
  return a != std::string::npos && b != std::string::npos && a < b;
}
/*
static void take_canvas_by_value(canvas sheet)
{
  std::cout << "take_canvas_by_value, sheet alive count: " << canvas::alive() << "\n";
}
*/
int main()
{
  // ------------------------------------------------------------------ given

  {
    // Nothing has been built yet, so nothing is alive. This one passes from
    // the start, and it is the baseline the next checks are read against.
    check(canvas::alive() == 0, "no canvas exists before any is built");
  }

  // --------------------------------------------------------------- to write

  {
    // The checks the questions ask for go here. `before` above tells whether
    // one string appears before another in the text of a file.
    check(before("<svg></svg>", "<svg", "</svg>"), "before reads the order of two tags");
  }

  // ============================= 1.1 =============================
  // 1.1 : width, height & centre
  {
    std::ostringstream out;
    canvas sheet(out, 640, 480);
    
    check(sheet.width() == 640,  "Check width()");
    check(sheet.height() == 480, "Check height()");
    
    point c = sheet.centre();
    check(c.x == 320.0 && c.y == 240.0, "Check centre()");
  }
  // 1.1 : Test "<svg></svg>" header
  {
    std::ostringstream out;
    
    {
      canvas sheet(out, 640, 480);
    }
    
    std::string const text = out.str();
    check(text.find("width=\"640\"") != std::string::npos,  "Header contains width");
    check(text.find("height=\"480\"") != std::string::npos, "Header contains height");
  }
  // ============================= 1.2 =============================

  // 1.2 : Test </svg> (should appear after destruction)
  {
    std::ostringstream out;
    check(canvas::alive() == 0, "No canvas alive right now");
    {
      canvas sheet(out, 400, 300);
      std::string const text_before = out.str();
      check(text_before.find("</svg>") == std::string::npos, "closing tag </svg> is absent while canvas exists");
      check(text_before.find("<svg") != std::string::npos,   "opening tag <svg is present after construction");
      check(canvas::alive() == 1, "One canvas alive");
    }
    
    // After destruction: </svg> should be in the stream
    std::string const text_after = out.str();
    check(text_after.find("</svg>") != std::string::npos, "</svg> appears");
    check(canvas::alive() == 0, "No canvas alive after destruction");
  }
  // ============================= 1.3 =============================
  // 1.3 : Test default case
  {
    // The delegating constructor does the same work as the other, once.
    std::ostringstream out;

    {
      canvas sheet(out);
      check(sheet.width() == 900 && sheet.height() == 900, "the default sheet is 900 by 900");
    }

    std::string const text = out.str();
    check(text.find("<svg") == text.rfind("<svg"),   "the header is written exactly once");
    check(text.find("</svg>") == text.rfind("</svg>"), "and so is the closing tag");
  }

  // ============================= 1.4 =============================
  /*
  {
    std::ostringstream file;
    
    std::cout << "Before : alive = " << canvas::alive() << "\n";
    std::cout << "Before: file.str() = \"" << file.str() << "\"\n\n";
    
    std::cout << "Creating: canvas sheet = file;\n";
    canvas sheet = file;
    
    std::cout << "Construction: alive = " << canvas::alive() << "\n";
    std::cout << "Construction: file.str() = \"" << file.str() << "\"\n\n";
    
    std::cout << "Calling: take_canvas_by_value(file);\n";
    take_canvas_by_value(file);
    
    std::cout << "After function : alive = " << canvas::alive() << "\n";
    std::cout << "After function : file.str() = \"" << file.str() << "\"\n\n";
  }
  
  std::cout << "Destruction: alive = " << canvas::alive() << "\n";
  */
  // ============================= 1.5 =============================
  // 1.5 : test alive
  {
    std::cout << "Before construction: " << canvas::alive() << "\n";
    int before = canvas::alive();
    {  
      std::ostringstream out1;
      canvas sheet1(out1, 100, 100);
      
      std::cout << "After first construction: " << canvas::alive() << "\n";
      int after_first = canvas::alive();
      {
        std::ostringstream out2;
        canvas sheet2(out2, 200, 200);
        
        std::cout << "After second construction: " << canvas::alive() << "\n";
        int after_second = canvas::alive();
        check(before == 0, "Before construction");
        check(after_first == 1, "After first construction");
        check(after_second == 2, "After second construction");
      }
      
      std::cout << "After first destruction: " << canvas::alive() << "\n";
      int after_inner = canvas::alive();
      check(after_inner == 1, "After first destruction");
    }
    std::cout << "After destructions: " << canvas::alive() << "\n";
    check(canvas::alive() == before, "Alive after the two destructions");
  }
  // ============================= 2.1 =============================
  {
    /* 
      Les warnings releves : 
      -> ordre reel d'initialisation ne correspond pas a l'ordre de declaration dans 
         la liste d'initialisation du constructeur
    */

  // ============================= 2.2 =============================
    /* 
      Avertissements : 
        Computed from the two above, and therefore established after them. Which
        is decided by the order of these declarations, and by nothing else.

      Erreurs : 
      -> Vu que les champs sont remplis dans l'ordre de declaration de la liste 
         d'initialisation du constructeur. Hors centre_ se base sur width_ et height_,
         donc si on deplace centre_ avant les autres champs, on ne peut pas instancier
         un canvas sans erreur.
    */
  }
  
  // ============================= 3.1 =============================
  {
    // The stroke count is per object, unlike the live count.
    std::ostringstream out;
    canvas sheet(out, 100, 100);

    sheet.line({0.0, 0.0}, {1.0, 1.0}, color{255, 0, 0}, 1.0);
    sheet.line({1.0, 1.0}, {2.0, 2.0}, color{0, 255, 0}, 1.0);

    check(sheet.strokes() == 2, "two lines, counted by the canvas that drew them");
  }

  // ============================= 3.2 =============================
  /*
    Ce qui se passerait si la copie etait autorisee:
    Le constructeur de original apppellerait sheet_.open_group() : ecrivant 
    "<g transform="...">" dans le flu.

    Le constructeur de copie (s'il existait) ne creerait pas un nouveau <g> 
    (il ne fait que copier la reference sheet_) et lierait simplement sheet_ 
    au meme canvas.

    Apres la destruction de original, on appellerait sheet_.close_group() qui ecrit "</g>"
    Si on appelait le destructeur de copy on appellerait aussi sheet_.close_group()
    ce qui ecrirait "</g>" pour la deuxieme fois (alors qu'il n'y a qu'une seule ouverture)

    Le resultat dans le flux serait :
    ``` svg
      <g transform="translate(10, 20)">
      </g>
      </g>
    ```
  */
  // ------------------------------------------------------------------ part 4

  if (failures == 0) { std::cout << "all checks passed\n"; }

  return failures == 0 ? 0 : 1;
}
