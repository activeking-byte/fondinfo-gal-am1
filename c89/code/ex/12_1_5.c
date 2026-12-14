#include <stdio.h>

/*@snip main*/
int Prossimo(void)
{
   static int ultimo = 0;  /* inizializzata una sola volta */

   ultimo++;
   return ultimo;
}
/*@end*/

int main()
{
   int n, i;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      printf("%d\n", Prossimo());
   return 0;
}
