void echange (int i, int j, int tab[]){
  int z = tab[i];
  tab[i] = tab[j];
  tab[j] = z;
}

void inserer (int n, int tab[]){
  int k = n;
  while (k > 0 && tab[k-1] > tab[k]){
    echange(k-1, k, tab);
    k--;
  }
}

void triInsertion(int n, int tab[]){
  for(int i = 0; i < n; i++){
    inserer(i, tab);
  }
}
