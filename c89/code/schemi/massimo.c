/* Schema: massimo e minimo (lezione 6). Dati qualsiasi fino a 0 escluso. */
#include <stdio.h>

/*@snip main*/
int main()
{
   int n, max, min;
   scanf("%d", &n);
   if (n == 0)
      printf("nessun dato\n");
   else {
      max = n;               /* il primo dato e' il massimo di un solo dato */
      min = n;
      scanf("%d", &n);
      while (n != 0) {
         if (n > max)
            max = n;
         if (n < min)
            min = n;
         scanf("%d", &n);
      }
      printf("max %d min %d\n", max, min);
   }
   return 0;
}
/*@end*/
