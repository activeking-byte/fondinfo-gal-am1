#include <stdio.h>
int main()
{
   int a, b, c, max;
   scanf("%d%d%d", &a, &b, &c);
   max = a;
   if (b > max)
      max = b;
   if (c > max)
      max = c;
   if (max % 2 == 0)
      printf("massimo %d, pari\n", max);
   else
      printf("massimo %d, dispari\n", max);
   return 0;
}
