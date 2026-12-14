/* Schema: contatore (lezione 5). Legge n e poi n interi; conta i pari. */
#include <stdio.h>

/*@snip main*/
int main()
{
   int n, i, x, c;
   scanf("%d", &n);
   c = 0;                    /* nessun dato esaminato: nessun pari */
   for (i = 0; i < n; i++) {
      scanf("%d", &x);
      if (x % 2 == 0)
         c++;                /* il dato ha la proprieta': uno in piu' */
   }
   printf("pari: %d\n", c);
   return 0;
}
/*@end*/
