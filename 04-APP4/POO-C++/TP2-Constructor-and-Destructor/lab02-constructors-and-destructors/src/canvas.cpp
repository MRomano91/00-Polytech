#include "canvas.hpp"

#include <ostream>

int canvas::alive_ = 0;

// ============================= 1.1 =============================

canvas::canvas(std::ostream& out, int width, int height) : out_(out) , width_(width), height_(height), centre_{width / 2.0, height / 2.0}
{
  // TO WRITE. Establish the four members from the two parameters, then
  // write the header. The reference to the stream must be established in the
  // initialiser list: a reference cannot be assigned afterwards.
  
  out_ << "<svg xmlns = \"http://www.w3.org/2000/svg\" width=\"" << width_ << "\" height=\"" << height_ << "\">\n"
       << "<rect width=\"100%\" height=\"100%\" fill=\"black\" />\n";
  alive_ = alive_ + 1;

  /* =========================== 2.3 =============================
    out_ = out ;
    width_ = width ;
    height_ = height ;
    centre_ = {width / 2.0, height / 2.0} ;

    Erreurs : 
    1.0 : out_ = out;
      error: cannot bind non-const lvalue reference of type 'std::ostream&' 
      to an rvalue of type 'std::ostream'
    
    2.0 : out_ = out;
      error: no viable overloaded '='

    Ce que le corp ne permet pas :
      impossible d'assigner une reference dans le corp d'un constructeur
  */
}

// ============================= 1.2 =============================

canvas::~canvas()
{
  out_ << "</svg>\n";
  alive_ = alive_ - 1;
}

// ============================= 1.3 =============================

// TO WRITE. This repeats the other constructor instead of calling it.
// Make it delegate, and check that the header is still written exactly once.
canvas::canvas(std::ostream& out) : canvas(out, 900, 900){}

// ============================= 3.1 =============================
void canvas::line(point a, point b, color const& stroke, double thickness)
{
  // TO WRITE.
  out_ << "<line x1=\"" << a.x << "\" y1=\""  << a.y
          << "\" x2=\"" << b.x << "\" y2=\""  << b.y 
          << "\" stroke=\"" << stroke.to_hex()
          << "\" stroke-width=\"" << thickness << "\" />\n"; 
  strokes_ = strokes_ + 1 ;
}

void canvas::open_group(std::string const& transform)
{
  // TO WRITE.
  out_ << "<g transform =\" "<< transform << "\">\n";
  depth_ = depth_ + 1 ;
}

void canvas::close_group()
{
  out_ << "</g>\n";
  depth_ = depth_ - 1 ;
}

int   canvas::width()   const { return width_;   }
int   canvas::height()  const { return height_;  }
point canvas::centre()  const { return centre_;  }
int   canvas::strokes() const { return strokes_; }
int   canvas::depth()   const { return depth_;   }

int canvas::alive() { return alive_; }

// ============================= 3.2 =============================
group::group(canvas& sheet, std::string const& transform) : sheet_(sheet)
{
  // TO WRITE. Open the group here, and close it in the destructor
  // below. Those two lines are the whole class.
  sheet_.open_group(transform);
}

group::~group()
{
  // TO WRITE.
  sheet_.close_group();
}
