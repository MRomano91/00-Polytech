#include <array>
#include <iostream>
#include <vector>

//sort
#include <algorithm>

//accumulate
#include <numeric>
/**
Exercice 5 - Structures de contrôle et vecteurs

  Pour chaque fonction, utilisez les éléments de l'interface des conteneurs
adéquats et les structures de contrôle adéquates pour répondre à la
problématique des fonctions.

  Pensez à tester les éventuels corner cases.
**/

std::array<int, 4> revert(std::array<int, 4> const &tab) {
  std::array<int, 4> res = {}; //decltype(tab) == retourne le même type que l'argument (tab)
  for(size_t i=0 ; i<tab.size() ; i++){
    res[i]=tab[tab.size()-(i+1)];
  }
  return res ;
}

std::vector<int> find_all(std::array<int, 4> const &tab, int const value) {
  std::vector<int> find = {};
  for(int i=0 ; i<tab.size() ; i++){ //for(auto &elem : tab) <=> for elem in tab en python (passage des valeurs de tab par référence)
    if(value == tab[i]){
      find.push_back(i);
    }
  }
  return find ;
}

std::vector<int> uniques(std::array<int, 4> const &tab) {
  std::vector<int> res ={} ;
  std::array<int, 4> const copy = tab;
  std::sort(copy.begin(),copy.end());
  res.push_back(copy[0]);
  for(int i=1 ; i<tab.size() ; i++){
    if(copy[i]>res[-1]){
      res.push_back(copy[i]);
    }
  }
  return res ;
}

int unique_sum(std::array<int, 4> const &tab) {
  std::vector<int> values = uniques(tab);
  int sum = std::accumulate(values.begin(),values.end(),0);
  return sum ;
}

int main() {
  std::array<int, 4> tab = {1, 2, 2, 3};
  // on peut passer ce tableau en argument d'une fonction comme ceci :
  revert(tab);
  return 0;
}