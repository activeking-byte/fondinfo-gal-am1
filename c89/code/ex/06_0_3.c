/*@snip main*/
#include <stdio.h>
int main()
{
   int i, x, somma;

   somma = 0;                         /* somma di nessun dato */
   for (i = 0; i < 3; i++)
   {
      scanf("%d", &x);
      somma += x;
      printf("%d\n", somma);
   }
   return 0;
}
/*@end*/
