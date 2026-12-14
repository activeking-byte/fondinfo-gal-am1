/*@snip main*/
#include <stdio.h>
int main()
{
   int n;                  /* dato appena letto */
   int prec, cand, succ;   /* finestra di tre dati consecutivi */
   int k;                  /* numero di dati validi letti */

   k = 0;
   prec = cand = succ = 0;
   scanf("%d", &n);
   while (n > 0)
   {
      k++;
      if (k == 1)
         cand = n;                 /* serve un secondo dato per decidere */
      else if (k == 2)
      {
         succ = n;                 /* il primo ha un solo vicino: succ */
         if (cand > succ)
            printf("%d\n", cand);
         else
            printf("%d\n", 0);
      }
      else                         /* k >= 3: la finestra scorre */
      {
         prec = cand;
         cand = succ;
         succ = n;
         if (cand > prec && cand > succ)
            printf("%d\n", cand);
         else
            printf("%d\n", 0);
      }
      scanf("%d", &n);
   }
   /* dopo il ciclo resta da giudicare l'ultimo dato valido */
   if (k == 1)
      printf("%d\n", cand);        /* unico dato: nessun vicino lo supera */
   else if (k >= 2)
   {
      if (succ > cand)             /* l'ultimo ha un solo vicino: cand */
         printf("%d\n", succ);
      else
         printf("%d\n", 0);
   }
   return 0;
}
/*@end*/
