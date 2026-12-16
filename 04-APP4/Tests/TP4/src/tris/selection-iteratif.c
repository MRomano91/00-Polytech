void echange (int i, int j, int tab[]){
  int z = tab[i];
  tab[i] = tab[j];
  tab[j] = z;
}

int min (int i, int n, int tab[]){
  int m = i;
  for(int j = i+1; j < n; j++){
    if (tab[j] < tab[m]){
      m = j;
    }
  }
  return m;
}

void triSelection (int n, int tab[]){
  for (int i = 0; i < n; i++){
    echange(i , min(i, n, tab), tab);
  }
}
