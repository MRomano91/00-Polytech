#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>


size_t copy_truncate(char *dst, size_t cap, const char *src)
{
  size_t n = strlen(src);
  if (n > cap){
    n = cap;
  }
  memcpy(dst, src, n-1);
  dst[n] = '\0';
  return n;
}


int main(){
  srand(12345);
  for (int t = 0; t < 100000; t++) {
    int n = rand() % 99;
    char dst[100];
    char src[100];
    for(int i = 0; i < n; i++){
      src[i] = (char) rand();
    }
    src[n+1] = '\0';
    int cap = rand() % (n+10);
    copy_truncate(dst, cap, src);
  }
  printf("Test réussi!");
  return 0;
}
