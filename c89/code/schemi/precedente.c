/* Schema: confronto con il precedente (lezione 6). Conta le salite, dati fino a 0 escluso. */
#include <stdio.h>

/*@snip main*/
int main()
{
   int n, prec, salite;
   salite = 0;
   scanf("%d", &n);
   if (n != 0) {
      prec = n;              /* il primo dato non ha un precedente */
      scanf("%d", &n);
      while (n != 0) {
         if (n > prec)
            salite = salite + 1;
         prec = n;           /* il dato corrente sara' il precedente del prossimo */
         scanf("%d", &n);
      }
   }
   printf("salite: %d\n", salite);
   return 0;
}
/*@end*/
