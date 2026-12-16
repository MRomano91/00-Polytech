void echange (int i, int j, int tab[]){
  int z = tab[i];
  tab[i] = tab[j];
  tab[j] = z;
}

void insererRec (int k, int n, int tab[]){
if (k > 0 && tab [k-1] > tab[k]) {
    echange(k-1, k, tab);
    insererRec(k-1, n, tab);
  }
}

void inserer (int n, int tab[]){
  insererRec(n, n, tab);
}

void triInsertion(int n, int tab[]){
  if (n > 0){
    triInsertion (n-1, tab);
    inserer(n-1, tab);
  }
}
