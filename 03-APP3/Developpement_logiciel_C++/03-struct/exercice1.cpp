/*
  Exercice 1 - Fraction

  Fournissez une implémentation d'une structure fraction représentant un nombre
  fractionnaire. Vous implémenterez sous forme de fonction ou d'opérateur
  surchargés les fonctionnalités suivantes:

  - addition fraction/fraction, entier/fraction, fraction/entier
  - soustraction fraction/fraction, entier/fraction, fraction/entier
  - multiplication fraction/fraction, entier/fraction, fraction/entier
  - division fraction/fraction, entier/fraction, fraction/entier
  - négation de fraction
  - conversion de la fraction en nombre réel double précision
  - insertion et extraction depuis un flux
*/

#include <iostream>

struct fraction {
  int num ; // numérateur
  int denom ; // dénominateur
  explicit operator double() const {
    return static_cast<double>(num) / static_cast<double>(denom) ;
  } //permet de faire double d = static_cast<double>(f) ;
};

fraction operator+(fraction const &f1 , fraction const &f2){
  int num = f1.num * f2.denom + f2.num * f1.denom ;
  int denom =  f1.denom * f2.denom ;
  return {num , denom} ;
}
fraction operator+(fraction const &f1 , int const n){
  int num = f1.num + n * f1.denom ;
  int denom = f1.denom ;
  return {num , denom} ;
}
fraction operator+(int const n , fraction const &f1){
  int num = n * f1.denom + f1.num ;
  int denom = f1.denom ;
  return {num , denom} ;
}

fraction operator-(fraction const &f1 , fraction const &f2){
  int num = f1.num * f2.denom - f2.num * f1.denom ;
  int denom =  f1.denom * f2.denom ;
  return {num , denom} ;
}
fraction operator-(fraction const &f1 , int const n){
  int num = f1.num - n * f1.denom ;
  int denom = f1.denom ;
  return {num , denom} ;
}
fraction operator-(int const n , fraction const &f1){
  int num = n * f1.denom - f1.num ;
  int denom = f1.denom ;
  return {num , denom} ;
}

fraction operator*(fraction const &f1 , fraction const &f2){
  int num = f1.num * f2.num ;
  int denom =  f1.denom * f2.denom ;
  return {num , denom} ;
}
fraction operator*(fraction const &f1 , int const n){
  int num = f1.num * n ;
  int denom = f1.denom ;
  return {num , denom} ;
}
fraction operator*(int const n , fraction const &f1){
  int num = n * f1.num ;
  int denom = f1.denom ;
  return {num , denom} ;
}

fraction operator/(fraction const &f1 , fraction const &f2){
  int num = f1.num * f2.denom ;
  int denom =  f1.denom * f2.num ;
  return {num , denom} ;
}
fraction operator/(fraction const &f1 , int const n){
  int num = f1.num ;
  int denom = f1.denom * n ;
  return {num , denom} ;
}
fraction operator/(int const n , fraction const &f1){
  int num = n * f1.denom ;
  int denom = f1.num ;
  return {num , denom} ;
}
fraction operator-(fraction const &f1){
  int num = - f1.num ;
  int denom = f1.denom ;
  return {num , denom} ;
}

std::ostream& operator<<(std::ostream &o , fraction const &f1){ //retourne une REFERENCE de ostream
  o<<f1.num<<"/"<<f1.denom ;
  return o ;
}
std::istream& operator>>(std::istream &is , fraction &f1){ //obliger de passer f1 en reference car l'opérateur 
  char slash = ' ';                                        //retourne une REFERENCE de istream
  is>>f1.num>>slash>>f1.denom ;
  return is;
}
int main(int, char **) {
  return 0 ;
}
