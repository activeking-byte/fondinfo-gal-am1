/*@snip main*/
#include <stdio.h>
int main()
{
   int b, corr, cont;

   corr = 0;                       /* la prima corsa e' di zeri... */
   cont = 0;                       /* ...e puo' avere lunghezza 0 */
   scanf("%d", &b);
   while (b == 0 || b == 1)
   {
      if (b == corr)
         cont++;
      else
      {
         printf("%d\n", cont);     /* la corsa si chiude: si stampa */
         corr = b;
         cont = 1;
      }
      scanf("%d", &b);
   }
   printf("%d\n", cont);           /* il terminatore chiude l'ultima corsa */
   return 0;
}
/*@end*/
