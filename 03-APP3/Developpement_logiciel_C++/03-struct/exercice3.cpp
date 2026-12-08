/*
  Exercice 3 - Nuage de points

  Q1 - Implémentez une structure représentant un point 3D pondéré par un réel.

  Q2 - Implémentez les opérateurs nécessaires pour extraire et insérer une
  instance de cette structure dans un flux.

  Q3 - Renseignez vous sur la fonction std::getline.
    Utilisez la pour lire un fichier texte contenant une quantité
    arbitraire de points pondérés. Cette fonction prendra en paramètre le nom du
    fichier à lire et renverra un std::vector de point 3D pondéré.

  Q4 - Implémentez une fonction calculant la distance entre deux points pondérés

  Q5 - Implémentez une fonction renvoyant le point le plus éloigné d'un point
    donné parmi tous les points stockés dans un std::vector de points pondérés.

  Q6 - Implémentez une fonction renvoyant le point le plus proche d'un point
    donné parmi tous les points stockés dans un std::vector de points pondérés.

  Q7 - Implémentez une fonction calculant le barycentre d'un ensemble de point
    stocké dans un std::vector. 
    
  Q8 - Implémentez une fonction calculant la distance entre le point le plus 
    proche et le plus éloigné du barycentre d'un ensemble de points.

  Chaque fonction devra être testée en isolation afin de s'assurer de son
  fonctionnement correct.
*/

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iostream>

struct Point3D {
  double x;
  double y;
  double z;
};

std::ostream& operator<<(std::ostream &o , Point3D const &P1){
  o<<P1.x<<P1.y<<P1.z ;
  return o ;
}
std::istream& operator>>(std::istream &is , Point3D &P1){
  is>>P1.x>>P1.y>>P1.z ;
  return is;
}

std::vector<Point3D> read_points_from_file(const std::string& filename) {
  std::vector<Point3D> pts;
  std::ifstream in(filename);
  if (!in) {std::cout <<"Error : Impossible d'ouvrir le fichier: " + filename + "\n";}

  std::string line;
  while (std::getline(in, line)) {
    if (line.empty()) {continue;};
    
    std::istringstream iss(line);
    Point3D p;
    if (iss >> p) {
      pts.push_back(p);
    } 
    else {
      std::cout << "Error : ligne ignorée (format incorrect): " + line + '\n';
    }
  }
}

double distance(Point3D const &P1 , Point3D const &P2){
  return std::sqrt( (P1.x - P2.x)*(P1.x - P2.x) + (P1.y - P2.y)*(P1.y - P2.y) + (P1.z - P2.z)*(P1.z - P2.z) ) ;
}

Point3D furthest_point(Point3D const &P , std::vector<Point3D> const &pts){
  if (pts.empty()){
    std::cout<<"Error : vecteur de points vide \n" ;
  }
  Point3D furthest = pts[0] ;
  double max_dist = distance(P , furthest) ;
  for (const auto& pt : pts){
    double dist = distance(P , pt) ;
    if (dist > max_dist){
      max_dist = dist ;
      furthest = pt ;
    }
  }
  return furthest ;
}

Point3D nearest_point(Point3D const &P , std::vector<Point3D> const &pts){
  if (pts.empty()){
    std::cout<<"Error : vecteur de points vide \n" ;
  }
  Point3D nearest = pts[0] ;
  double min_dist = distance(P , nearest) ;
  for (const auto& pt : pts){
    double dist = distance(P , pt) ;
    if (dist < min_dist){
      min_dist = dist ;
      nearest = pt ;
    }
  }
  return nearest ;
}

Point3D barycenter(std::vector<Point3D> const &pts){
  if (pts.empty()){
    std::cout<<"Error : vecteur de points vide \n" ;
  }
  Point3D bary{0.0 , 0.0 , 0.0} ;
  for (const auto& pt : pts){
    bary.x += pt.x ;
    bary.y += pt.y ;
    bary.z += pt.z ;
  }
  bary.x /= pts.size() ;
  bary.y /= pts.size() ;
  bary.z /= pts.size() ;
  return bary ;
}

double distance_near_far_barycenter(std::vector<Point3D> const &pts){
  if (pts.empty()){
    std::cout<<"Error : vecteur de points vide \n" ;
  }
  Point3D bary = barycenter(pts) ;
  Point3D min_dist = nearest_point(bary , pts) ;
  Point3D max_dist = furthest_point(bary , pts) ;

  return distance(max_dist , min_dist) ;
}

int main(int, char **) {}
