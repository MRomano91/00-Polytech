/*@
  requires n > 0 ;
  requires \valid(a + (0..n-1));
  requires \valid(b + (0..n-1));
  
  assigns \nothing ; 

  ensures 0 <= \result <= n ;
  ensures \forall integer k; 0 <= k < \result ==> a[k] == b[k] ;
  ensures \result < n ==> a[\result] != b[\result] ;
*/
int prefixes(int n, int a[], int b[]){
  int i = 0;
  // loop assigns est ce que la boucle a le droit de modifier
  // loop variant est une valeur qui decroit mais reste positive dans la boucle
  // loop invariant est une condition qui reste vrai avant et pendant la boucle mais la stop si plus respecté
  
  /*@
    loop assigns i;
    loop invariant 0 <= i <= n ;
    loop invariant \forall integer k; 0 <= k < i ==> a[k] == b[k] ;
    loop variant n - i ;
  */
  while(i < n && a[i] == b[i]){
    i++;
  }
  return i;
}
