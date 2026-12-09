#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

int len (int a[]){
  if (sizeof(a) < 1 || a == NULL) { return 0; }
  return sizeof(a) / sizeof(a[0]);
}

bool est_trie (int a[]){
  if (len(a) == 0) { return true; }
  for(int i = 0 ; i<len(a)-1 ; i++){
    if (a[i] > a[i+1]){
      return false ;
    }
  }
  return true ;
}

void tri(int a[]) {
  int n = len(a);
  if (n < 2) { return; }

  int m = n / 2;
  tri(a);
  tri(a + m);

  // fusion des deux moitiés dans un tableau temporaire
  int tmp[n];
  int i = 0, j = m, k = 0;
  while (i < m && j < n)
      tmp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
  while (i < m) tmp[k++] = a[i++];
  while (j < n) tmp[k++] = a[j++];

  for (k = 0; k < n; k++) a[k] = tmp[k];
}

/*@
  // preconditions :
  requires \valid(a + (0..n-1));
  requires \forall integer i,j ; 0 <= i < j < n ==> a[i] <= a[j] ;

  // postconditions :
  ensures 0 <= \result <= n ;
  ensures \forall integer i ; 0 <= i < \result ==> a[i] < key ;
  ensures \result < n ==> a[\result] >= key ;
*/
int lower_bound(int n, int a[], int key)
{
  int lo = 0, hi = n;
  while (lo < hi) {
    int mid = lo + (hi - lo) / 2;
    if (a[mid] <= key)
      lo = mid + 1;
    else
      hi = mid;
  }
  return lo;
}

int main(void)
{
  srand(12345);
  for (int t = 0; t < 100000; t++) {
    int n = rand() % 10, a[10];
    for (int i = 0; i < n; i++) {
      a[i] = rand() % 5;
    }
    int key = rand() % 6;
    if (n < len(a)) { continue ; }
    tri(a);
    int l = lower_bound(n, a, key);
    assert(l == n || a[l] >= key);
  }
  printf("Test réussi!\n");
  return 0;
}
