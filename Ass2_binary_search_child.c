#include <stdio.h>
#include <stdlib.h>
int main(int argc, char *argv[])
{
    int a[50], n, key;
    int i, low, high, mid;

    n = argc - 2;

    for (i = 0; i < n; i++)
        a[i] = atoi(argv[i + 1]);

    key = atoi(argv[n + 1]);

    low = 0;
    high = n - 1;

     while (low <= high)
     {
         mid = (low + high) / 2;

         if (a[mid] == key)
         {
              printf("Element found at position %d\n", mid + 1);
              return 0;
         }
         else if (a[mid] < key)
         {
              low = mid + 1;
         }
         else
         {
              high = mid - 1;
         }
     }

     printf("Element not found\n");

     return 0;
}
