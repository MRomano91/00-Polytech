#include<stdint.h>

/*@ requires \separated(tab + (gauche .. droite - 1), annexe + (gauche .. droite - 1));
*/
void copier(int annexe[], int tab[], int gauche, int droite){
  for(int i = gauche; i < droite; i++){
    tab[i] = annexe[i];
  }
}

/*@requires \separated(tab + (gauche .. droite-1), annexe + (gauche .. droite-1));
*/
void fusion (int gauche, int milieu, int droite, int tab[], int annexe[]){
  int i = gauche;
  int j = milieu;
  int k = gauche;
   */
  while (i < milieu || j < droite){
    if(j == droite || (i < milieu && tab[i] <= tab[j])){
      annexe[k] = tab[i];
      i++;
    } else {
      annexe[k] = tab[j];
      j++;
    }
    k++;
  }
  copier(annexe, tab, gauche, droite);
}

/*@ requires \separated(tab + (gauche .. droite - 1), annexe + (gauche .. droite - 1));
 */
void triFusionRec (int gauche, int droite, int tab[], int annexe[]){
  if(gauche < droite - 1){
    int milieu = gauche + (droite - gauche) / 2;
    triFusionRec(gauche, milieu, tab, annexe);
    triFusionRec(milieu, droite, tab, annexe);
    fusion(gauche, milieu, droite, tab, annexe);
  }
}

void triFusion (int n, int tab[]){
  int annexe[n];
  //@admit \valid(annexe + (0 .. n-1));
  //@admit \separated(tab + (0 .. n-1) , annexe + (0 .. n-1));
  triFusionRec(0, n, tab, annexe);
}
