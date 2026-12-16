int maxRec (int maxCourrant, int i, int n, int tab[]){
  if (i == 0){return maxCourrant;}
  else if (tab[i-1] > maxCourrant){return maxRec(tab[i-1], i-1, n, tab);}
  else return maxRec(maxCourrant, i-1, n, tab);
}



/*@
  requires n > 0 ;
  requires \valid(tab + (0..n-1));
  requires \forall integer i,j ; 0 <= i < j < n ==> a[i] <= a[j] ;
*/
int max(int n, int tab[]){
  int maxCourrant = tab[n-1];
  for(int i = n-1; i>0; i--){
    if(tab[i-1] > maxCourrant){
        maxCourrant = tab[i-1];
      }
  }
  return maxCourrant;
}
