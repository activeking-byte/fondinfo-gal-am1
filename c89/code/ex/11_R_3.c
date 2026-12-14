/*@snip main*/
#include <stdio.h>
#define DIM 10
int main()
{
   int M[DIM][DIM];
   int r, c, x, i, j, inf, sup, med, pos, trovato;

   scanf("%d %d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);
   scanf("%d", &x);

   trovato = 0;
   for (i = 0; i < r; i++)          /* una ricerca binaria per riga */
   {
      inf = 0;
      sup = c - 1;
      pos = -1;
      while (pos == -1 && inf <= sup)
      {
         med = (inf + sup) / 2;
         if (M[i][med] == x)
            pos = med;
         else if (M[i][med] < x)
            inf = med + 1;
         else
            sup = med - 1;
      }
      if (pos != -1)
      {
         printf("riga %d colonna %d\n", i, pos);
         trovato = 1;
      }
   }
   if (!trovato)
      printf("assente\n");
   return 0;
}
/*@end*/
