/*@snip main*/
#include <stdio.h>
int main()
{
   int n, max;

   scanf("%d", &n);
   if (n == 0)
      printf("nessun dato\n");
   else
   {
      max = n;                     /* il primo dato e' il massimo dei dati visti */
      scanf("%d", &n);
      while (n != 0)
      {
         if (n > max)
            max = n;
         scanf("%d", &n);
      }
      printf("massimo: %d\n", max);
   }
   return 0;
}
/*@end*/
