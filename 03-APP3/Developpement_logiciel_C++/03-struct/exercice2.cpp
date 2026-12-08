/*
  Exercice 2 - Tableau 2D

  On désire implémenter un tableau dynamique à deux dimensions. Pour ce faire,
  on considérera qu'un tableau 2D se stocke dans un tableau dynamique standard
  et que, lorsque sa largeur et sa hauteur sont disponibles, on peut calculer la
  position linéaire n d'un élément de coordonnées (i,j) par la formule :

    n = i*largeur + j

  Q1 - Proposez une structure tableau2D qui suit cette spécification.

  Q2 - Surchargez l'opérateur () pour accéder à l'élément (i,j) du tableau.

  Q3 - Surchargez l'opérateur d'insertion de flux afin d'affichez vos tableaux

  Q4 - Fournissez sous forme de fonction un moyen d'obtenir la somme des
  éléments du tableau

  Q5 - Implémentez les fonctions membres begin() et end()
  permettant d'utiliser votre structure dans une boucle for par interval
*/

#include <iostream>
#include <vector>

struct tab{
  int largeur ;
  int hauteur ;
  std::vector<int> data ;

  tab(int _l , int _h)
    : largeur{_l} , hauteur{_h} , data(_l*_h , 0) {}
  
  int operator() (std::size_t const i , std::size_t const j){
    if (i<0 || i>=hauteur || j<0 || j>=largeur){
      std::cerr<<"Index out of range"<<std::endl ;
    }
    return data[i*largeur + j] ;
  }

  auto begin() const{
    return data.begin();
  }
  auto end() const{
    return data.end();
  }
};

// Q3 - Surcharger l'opérateur d'insertion de flux
std::ostream& operator<<(std::ostream& os, const tab& t){
  for(int i = 0; i < t.hauteur; ++i){
    for(int j = 0; j < t.largeur; ++j){
      os << t.data[i * t.largeur + j] << " ";
    }
    os << std::endl;
  }
  return os;
}

int sum_tab(tab const &t){
  int sum = 0 ;
  for (auto& elem : t){
    sum += elem ;
  }
  return sum ;
}

int main(int, char **) {
  return 0 ;
}