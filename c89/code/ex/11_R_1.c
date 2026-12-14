/*@snip main*/
#include <stdio.h>
#define DIM 10
int main()
{
   int M[DIM][DIM], S[DIM];
   int r, c, i, j, k, imin, t;

   scanf("%d %d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);

   for (i = 0; i < r; i++)          /* S[i] = somma della riga i */
   {
      S[i] = 0;
      for (j = 0; j < c; j++)
         S[i] = S[i] + M[i][j];
   }

   for (i = 0; i < r - 1; i++)      /* selezione sulle somme */
   {
      imin = i;
      for (j = i + 1; j < r; j++)
         if (S[j] < S[imin])
            imin = j;
      t = S[i];
      S[i] = S[imin];
      S[imin] = t;
      for (k = 0; k < c; k++)       /* la riga segue la sua somma */
      {
         t = M[i][k];
         M[i][k] = M[imin][k];
         M[imin][k] = t;
      }
   }

   for (i = 0; i < r; i++)
   {
      for (j = 0; j < c; j++)
      {
         if (j > 0)
            printf(" ");
         printf("%d", M[i][j]);
      }
      printf("\n");
   }
   return 0;
}
/*@end*/
