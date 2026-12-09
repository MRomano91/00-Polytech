#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <limits.h>

int rle_decode(unsigned char out[], int cap, int n, int count[],
               unsigned char value[]) {
  int written = 0;
  int i, k;

  for (i = 0; i < n; i++) {

    if (written + count[i] > cap)
      return -1;
    for (k = 0; k < count[i]; k++)
      out[written++] = value[i];
  }
  return written;
}

int small(){
  return rand() % 31;
}

int big(){
  return INT_MAX - 100 + rand() % 100;
}

int main(void) {
  srand(12345);
  static unsigned char out[4096];
  long long checksum = 0;
  int i, j;

  // Test avec des petites plages
  for (i = 0; i < 2000; i++) {
    int n = 1 + rand() % 20;
    int c[20];
    unsigned char v[20];
    for (j = 0; j < n; j++) {
      c[j] = rand() % 31;
      v[j] = (unsigned char) (rand() % 256);
    }
    rle_decode(out, 300, n, c, v);
  }

  // Test avec des grandes plages
  for (i = 0; i < 2000; i++) {
    int n = 1 + rand() % 20;
    int c[20];
    unsigned char v[20];
    for (j = 0; j < n; j++) {
      c[j] = INT_MAX - 100 + rand() % 100;
      v[j] = (unsigned char) (rand() % 256);
    }
    rle_decode(out, 300, n, c, v);
  }

  // Test avec un mélange de petites et de grandes plages
  for (i = 0; i < 2000; i++) {
    int n = 1 + rand() % 20;
    int c[20];
    unsigned char v[20];
    for (j = 0; j < n/2; j++) {
      if (rand()%2){
        c[j] = small();
      }
      else{
        c[j] = big();
      }
      v[j] = (unsigned char) (rand() % 256);
    }
    rle_decode(out, 300, n, c, v);
  }
  printf("Test réussi!");
  return 0;
}
