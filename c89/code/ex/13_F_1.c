/*@snip main*/
#include <stdio.h>

int main()
{
   int i, base;
   int arr[10];
   int *parr[5];

   scanf("%d", &base);
   for (i = 4; i >= 0; i--)
      *(parr + i) = arr + 9 - 2 * i;
   for (i = 0; i < 10; i++)
      arr[i] = base + i;
   printf("%d\n", *(*parr - 1));
   for (i = 0; i < 10; i++)
   {
      i++;
      arr[i] = i + arr[i];
   }
   printf("%d\n", *(*(parr + 3) + 1));
   return 0;
}
/*@end*/
