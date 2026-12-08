/*
  Exercice 2 - Morpion

  Nous allons écrire un jeu simpliste de morpion. Le morpion est un jeu à deux
  joueurs qui consiste, à tour de rôle, de poser une croix (X) ou un rond (O)
  dans une grille 3x3. Un joueur gagne s'il aligne 3 symboles identiques en
  ligne, colonne ou diagonale.

  Q1 - Définissez un type 'grille' à base de std::array pour représenter la
  grille de jeu

  Q2 - Créez une valeur booléenne 'fin' valant false. Utilisez-la dans une
  boucle while dont la condition d'arrêt est le fait que cette variable vaille
  true. Vérifiez que le programme ne s'arrête pas.

  Q3 - Créez à l'endroit adéquat une variable 'symbole' de type char. Cette
  variable vaut 'X' au démarrage. Faites en sorte que, à chaque tour de boucle
  while, sa valeur alterne entre 'X' et 'O'.

  Q4 - Modifiez la boucle afin d'afficher un texte invitant le symbole courant à
  entrer sa position de jeu. Lisez ensuite une paire d'entiers entre 0 et 2.
  Cette paire d'entiers représente la coordonnée (x,y) dans la grille où le
  symbole courant doit être placé.

  Q5 - Construisez à l'endroit adéquat une variable de type 'grille' et mettez à
  jour sa valeur et affichez la à chaque itération.

  Q6 - Implémentez une série de tests qui vérifie après chaque coup si le joueur
  courant a gagné. Si c'est le cas, annoncez sa victoire et mettez la variable
  fin à true pour arrêter le jeu.

  QBONUS - Ajoutez tous les tests nécessaires à la capture des erreurs dues à
  l'entrée des positions des joueurs : case hors grille, case déjà utilisée, etc
  ...
*/

#include <array>
#include <iostream>

void test_index(int &val){
  std::cin>>val ;
  while(val<0 || val>2){
    std::cout<<"Try again :"<<std::endl;
    std::cin>>val ;
  }
}

void print_grille(std::array<std::array<char,3>,3> const &g){
  std::cout<<" ----------- "<<std::endl ;
  for(size_t i=0 ; i<g.size() ; i++){
    for(auto &elem : g[i]){
      std::cout<<"| "<<elem<<' ';
    }
    std::cout<<'|'<<std::endl ;
    std::cout<<" ----------- "<<std::endl ;
  }
}

bool test_vert (std::array<std::array<char,3>,3> const &g , int const &i){
  //std::cout<<"Vert "<<i<<std::endl ;
  return ( (g[0][i] == g[1][i]) && (g[2][i] == g[1][i]) && (g[1][i] !='.') );
}
bool test_hori (std::array<std::array<char,3>,3> const &g , int const &i){
  //std::cout<<"Hori "<<i<<std::endl ;
  return ( (g[i][0] == g[i][1]) && (g[i][2] == g[i][1]) && (g[i][1] !='.') );
}
bool test_diag (std::array<std::array<char,3>,3> const &g){
  //std::cout<<"Diag"<<std::endl ;
  bool diag1 = ( (g[0][0] == g[1][1]) && (g[2][2] == g[1][1]) && (g[1][1] !='.') );
  bool diag2 = ( (g[0][2] == g[1][1]) && (g[2][0] == g[1][1]) && (g[1][1] !='.') );
  return (diag1 || diag2) ;
}

bool test_win (std::array<std::array<char,3>,3> const &g){
  bool vert0 = test_vert(g,0) , vert1 = test_vert(g,1) , vert2 = test_vert(g,2);
  bool hori0 = test_hori(g,0) , hori1 = test_hori(g,1) , hori2 = test_hori(g,2); 
  bool diag = test_diag(g);
  return (vert0 || vert1 || vert2 || hori0 || hori1 || hori2 || diag) ;
}

bool test_full (std::array<std::array<char,3>,3> const &g){
  for(size_t i=0 ; i<g.size() ; i++){
    for(auto &elem : g[i]){
      if(elem=='.'){
        return false ;
      }
    }
  }
  return true ;
}

bool detect_end (std::array<std::array<char,3>,3> const &g){
  return (test_win(g) || test_full(g));
}

int main(int, char **) { 
  using grille = std::array<std::array<char,3>,3> ;
  grille map = { {{'.' , '.' , '.'},{'.' , '.' , '.'},{'.' , '.' , '.'}} };
  /*std::pair<int,int> coords = {0,0};
  int &line = coords.first ; 
  int &colu = coords.second ;*/
  bool fin = false ;
  char symbole = 'X' ;
  while(!fin){
    print_grille(map);
    bool valide = false ;
    std::cout<<symbole<<" : choose your position :\n" ;
    while(!valide){
      int line = -1 , colu = -1 ;
      std::cout<<"line : " ;
      test_index(line) ;
      std::cout<<"Column : " ;
      test_index(colu) ;
      if(map[line][colu]=='.'){
        map[line][colu]=symbole;
        valide = true ;
      }
      else {
        std::cout<<"Position occupied , try again !"<<std::endl;
      }
    }
    fin = detect_end(map) ;
    if ( (symbole == 'O') && (!fin) ){
      symbole = 'X';
    }
    else if( (symbole == 'X') && (!fin) ){
      symbole = 'O';
    }
    //std::cout<<symbole<<std::endl;
    //std::cin>>fin ;

  }
  print_grille(map);
  if(test_full(map)){
    std::cout<<"No winner !";
  }
  else {
    std::cout<<"Well done player "<<symbole ;
  }
  return 0; 
}
