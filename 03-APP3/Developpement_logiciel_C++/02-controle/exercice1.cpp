/*
  Exercice 1 - Avis de recherche

  Q1 - Obtenez un entier aléatoire entre 0 et RAND_MAX.
  Pour ce faire, consultez la documentation de std::rand.

  Q2 - Convertissez le en réel compris dans l'intervalle [1, 20]

  Q3 - De la même façon, remplissez le tableau data de valeurs réelles
  aléatoires comprises entre 1 et 20.

  Q4 - Affichez le contenu du tableau ainsi rempli

  Q5 - Ecrivez le code nécessaire pour
  parcourir le tableau data et insérer dans un tableau resultats les index des
  valeurs supérieurs à 15

  Q6 - Affichez le tableau ainsi rempli et vérifiez vos résultats

*/

#include <cmath>
#include <ctime>
#include <iostream>
#include <vector>
#include <algorithm>

float rand_float (){
  // Q1
  int randi = std::rand(); //
  //printf("Random value on [0,%d]: %d\n", RAND_MAX);
  
  // Q2
  float randf = static_cast<float>(randi);
  randf /= RAND_MAX ;            //passage entre 0 et 1
  randf = randf * 19.0f + 1.0f ; //passage entre 1 et 20
  
  return randf ;
}

std::vector<float> index_sup(std::vector<float> const &tab , float const min) {
  std::vector<float> res ={} ;
  for(int i=0 ; i<static_cast<int>(tab.size()) ; i++){
    if(tab[i]>min){
      res.push_back(i);
    }
  }
  //std::sort(res.begin(),res.end());
  return res ;
}

void print_tab(std::vector<float> const tab){
  for(size_t i=0 ; i<tab.size() ; i++){
    std::cout<<tab[i]<<std::endl ;
  }
}


int main(int, char **) {
  std::srand(std::time(nullptr));
  std::vector<float> data(20);
  
  // Q3
  for(size_t i=0 ; i<data.size() ; i++){
    data[i] = rand_float() ;
  }
  
  // Q4
  print_tab(data);

  // Q5
  auto index = index_sup (data , 15);

  // Q6
  print_tab(index);
  return 0;
}
