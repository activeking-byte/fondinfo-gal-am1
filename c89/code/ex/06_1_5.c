/*@snip main*/
#include <stdio.h>
int main()
{
   int n, prec, salite;

   salite = 0;
   scanf("%d", &n);
   if (n != 0)
   {
      prec = n;                    /* il primo dato non ha un precedente */
      scanf("%d", &n);
      while (n != 0)
      {
         if (n > prec)
            salite++;
         prec = n;                 /* il dato attuale fa da precedente al prossimo */
         scanf("%d", &n);
      }
   }
   printf("salite: %d\n", salite);
   return 0;
}
/*@end*/
