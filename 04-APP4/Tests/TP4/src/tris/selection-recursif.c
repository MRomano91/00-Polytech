void echange (int i, int j, int tab[]){
  int z = tab[i];
  tab[i] = tab[j];
  tab[j] = z;
}

int minAux (int i, int n, int tab[], int currentMin){
  if(i == n){
    return currentMin;
  }
  else if (tab[i] < tab[currentMin]){
    return minAux(i+1, n, tab, i);
  }
  else {
    return minAux(i+1, n, tab, currentMin);
  }
}

int min (int i, int n, int tab[]){
  return minAux(i+1, n, tab, i);
}

void triSelectionAux (int i, int n, int tab[]){
  if(i == n){
    return;
  }
  else{
    echange(i, min(i, n, tab), tab);
    triSelectionAux(i+1, n, tab);
  }
}

void triSelection (int n, int tab[]){
  triSelectionAux(0, n, tab);
}
