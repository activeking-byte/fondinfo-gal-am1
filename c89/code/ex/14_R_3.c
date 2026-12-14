/*@snip main*/
#include <stdio.h>
#define DIM 10

void OrdinaRiga(int M[][DIM], int i, int c)
{
   int j, k, imin, t;

   for (j = 0; j < c - 1; j++)
   {
      imin = j;
      for (k = j + 1; k < c; k++)
         if (M[i][k] < M[i][imin])
            imin = k;
      t = M[i][j];
      M[i][j] = M[i][imin];
      M[i][imin] = t;
   }
}

int Uguali(int M[][DIM], int i, int j, int c)
{
   int k;

   for (k = 0; k < c; k++)
      if (M[i][k] != M[j][k])
         return 0;
   return 1;
}

int main()
{
   int M[DIM][DIM];
   int r, c, i, j, coppie;

   scanf("%d %d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);
   for (i = 0; i < r; i++)
      OrdinaRiga(M, i, c);
   coppie = 0;
   for (i = 0; i < r; i++)
      for (j = i + 1; j < r; j++)
         if (Uguali(M, i, j, c))
         {
            printf("righe %d %d\n", i, j);
            coppie++;
         }
   printf("coppie: %d\n", coppie);
   return 0;
}
/*@end*/
