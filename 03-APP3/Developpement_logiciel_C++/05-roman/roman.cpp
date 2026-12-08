# include <array>
# include <iostream>
# include <iterator>

/*
  Répondez dans l'ordre aux questions.
  Détaillez en commentaire le fonctionnement et le choix des
  algorithmes utilisés.

  Pensez à répondre aux questions contenus dans check.hpp !
*/

std::string simple_numerals_to_roman( int a) {
  if(a<4){return std::string(a, 'a');}
  if(a==4){return "IV";}
  if(a==5){return "V";}
  if(a==9){return "IX";}
  if(a<50 && a%10==0){a = (a/10) ; return std::string(a,'X');}
  if(a%50==0 && a<100){a= (a/50) ; return std::string(a,'L');}
  if(a<500 && a%100==0){a= (a/100) ; return std::string(a,'C');}
  if(a%500==0 && a<1000){a = (a/500) ; return std::string(a,'D');}
  if(a>=1000 && a%1000==0){a= (a/1000) ; return std::string(a,'M');}
  return " ";
}

std::string struct_numerals_to_roman( int a) {
  std::string res = "";
  if(a>=1000){
    res = res + simple_numerals_to_roman(a - (a%1000) ); 
    a = a - (a/1000)*1000;
  } 
  if(a>=500){
    res = res + simple_numerals_to_roman(a - (a%500) ); 
    a = a - 500 ;
  }
  if(a>=100){
    res = res + simple_numerals_to_roman(a - (a%100) ); 
    a = a - (a/100)*100;
  }
  if(a>=50){
    res = res + simple_numerals_to_roman(a - (a%50) ); 
    a = a - 50 ;
  }
  if(a>=10){
    res = res + simple_numerals_to_roman(a - (a%10) ); 
    a = a - (a/10)*10;
  }
  if(a==9){
    res = res + simple_numerals_to_roman(9); 
    a = 0;
  }
  if(a>=5){
    res = res + simple_numerals_to_roman(a - (a%5) ); 
    a = a - (a/5)*5 ;
  }
  if(a==4){
    res = res + simple_numerals_to_roman(4); 
    a = 0;
  }
  if(a>=1){
    res = res + simple_numerals_to_roman(a); 
    a = 0;
  }
  std::string _900 = "DCCCC" ;
  if(res.find(_900) != std::string::npos){
    res.replace(res.find( _900 ),_900.length(),"CM");
  }
  std::string _90 = "LXXXX" ;
  if(res.find(_90) != std::string::npos){
    res.replace(res.find( _90 ),_90.length(),"XC");
  }
  if(a==0){return res;}

  return " ";
}

# include "check.hpp"

 int main() {
  //run_tests();
  for( int a = 1 ; a<5000 ; a++){
    std::cout<< struct_numerals_to_roman(a) + "\n" ;
  }
  return 0;
}
