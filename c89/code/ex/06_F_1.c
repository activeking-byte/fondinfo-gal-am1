/*@snip main*/
#include <stdio.h>
int main()
{
   int n, a, b, k, c, pmin, vmin, minimo;

   a = 0;                          /* penultimo dato letto */
   b = 0;                          /* ultimo dato letto: il candidato */
   k = 0;                          /* dati validi letti finora: b e' il k-esimo */
   c = 0;                          /* minimi locali trovati */
   pmin = 0;                       /* posizione del minimo locale piu' basso */
   vmin = 0;                       /* il suo valore (usato solo se c > 0) */
   scanf("%d", &n);
   while (n > 0)
   {
      /* arrivato n, si puo' giudicare b, che ora conosce il vicino destro */
      if (k >= 1)
      {
         minimo = 0;
         if (k == 1 && b < n)      /* primo dato: solo il vicino destro */
            minimo = 1;
         else if (k >= 2 && b < a && b < n)
            minimo = 1;
         if (minimo)
         {
            printf("posizione %d: %d\n", k, b);
            if (c == 0 || b < vmin)
            {
               vmin = b;
               pmin = k;
            }
            c++;
         }
      }
      a = b;
      b = n;
      k++;
      scanf("%d", &n);
   }
   /* dopo il terminatore resta da giudicare l'ultimo dato, b */
   if (k == 0)
      printf("nessun dato\n");
   else
   {
      minimo = 0;
      if (k == 1)                  /* dato unico: nessun vicino */
         minimo = 1;
      else if (b < a)              /* ultimo dato: solo il vicino sinistro */
         minimo = 1;
      if (minimo)
      {
         printf("posizione %d: %d\n", k, b);
         if (c == 0 || b < vmin)
         {
            vmin = b;
            pmin = k;
         }
         c++;
      }
      if (c == 0)
         printf("minimi: 0\n");
      else
         printf("minimi: %d, il minore in posizione %d\n", c, pmin);
   }
   return 0;
}
/*@end*/
