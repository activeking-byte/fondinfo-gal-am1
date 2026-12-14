/*@snip main*/
#include <stdio.h>
int main()
{
   int n, somma, cont;

   somma = 0;
   cont = 0;
   scanf("%d", &n);
   while (n >= 0)
   {
      somma = somma + n;           /* accumulatore di 1.1 */
      cont++;                      /* contatore, come in 1.2 ma senza condizione */
      scanf("%d", &n);
   }
   if (cont > 0)
      printf("media: %.2f\n", (float) somma / cont);
   else
      printf("nessun dato\n");
   return 0;
}
/*@end*/
