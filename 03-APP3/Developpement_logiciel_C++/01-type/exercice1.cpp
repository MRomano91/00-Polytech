/*
  Exercice 1 - Type de bases

  Le programme suivant calcule la moyenne de 10 valeurs numériques.
  Le résultat est ensuite affiché.

  Q1 - Le résultat est il correct ?
      Non
  Q2 - Quelle est la source de l'erreur ?
      on divise un entier par un entier -> résultat entier + stoqué dans une variable entière, ici : 69/10 = 6
  Q3 - Corrigez le code afin d'obtenir le bon résultat.
*/

#include <iostream>

int main(int, char **) {
  /*int moyenne ... */
  float moyenne = 0.0;

  moyenne = moyenne + 3;
  moyenne = moyenne + 5;
  moyenne = moyenne + 1;
  moyenne = moyenne + 9;
  moyenne = moyenne + 4;
  moyenne = moyenne + 2;
  moyenne = moyenne + 8;
  moyenne = moyenne + 17;
  moyenne = moyenne + 9;
  moyenne = moyenne + 11;

  moyenne = moyenne / 10.0f;

  std::cout << "La moyenne est: " << moyenne << "\n";

  return 0;
}
