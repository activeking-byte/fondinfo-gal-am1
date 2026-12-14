/*@snip main*/
#include <stdio.h>
int main()
{
   int n, d, somma;

   scanf("%d", &n);
   somma = 0;
   for (d = 1; d < n; d++)
   {
      if (n % d == 0)
         somma = somma + d;
   }
   if (somma == n)
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
/*@end*/
