/*@snip main*/
#include <stdio.h>
int main()
{
   int n, i, somma;

   scanf("%d", &n);
   somma = 0;
   for (i = 1; i <= n; i++)
      somma += i;
   printf("%d\n", somma);
   return 0;
}
/*@end*/
