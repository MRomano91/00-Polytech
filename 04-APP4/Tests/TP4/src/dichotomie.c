int binarySearch(int a[], int n, int key) {
  int low = 0; int high = n - 1;
  while (low <= high) {
    int mid = low + (high - low) / 2;
    int midVal = a[mid];
    if (midVal < key)
      low = mid + 1;
    else if (midVal > key)
      high = mid - 1;
    else
      return mid;
   }
  return - 1;
 }
