/*@snip main*/
#include <stdio.h>
#define DIM 10
int main()
{
   int M[DIM][DIM];
   int r, c, i, j, g, a, b, t;

   scanf("%d %d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);

   for (i = 0; i < r; i++)
   {
      g = 0;                        /* MCD degli elementi visti finora: 0 e' l'elemento neutro */
      for (j = 0; j < c; j++)
      {
         a = g;
         b = M[i][j];
         while (b != 0)             /* Euclide */
         {
            t = a % b;
            a = b;
            b = t;
         }
         g = a;
      }
      printf("riga %d: %d\n", i, g);
   }
   for (j = 0; j < c; j++)
   {
      g = 0;
      for (i = 0; i < r; i++)
      {
         a = g;
         b = M[i][j];
         while (b != 0)
         {
            t = a % b;
            a = b;
            b = t;
         }
         g = a;
      }
      printf("colonna %d: %d\n", j, g);
   }
   return 0;
}
/*@end*/
