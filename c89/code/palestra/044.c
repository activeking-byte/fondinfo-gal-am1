/*@snip main*/
#include <stdio.h>
#define DIM 10
int main()
{
   int M[DIM][DIM], R[DIM * DIM], r, c, i, j, k;
   int alto, basso, sx, des;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);
   alto = 0;
   basso = r - 1;
   sx = 0;
   des = c - 1;
   k = 0;
   while (alto <= basso && sx <= des)
   {
      for (j = sx; j <= des; j++)
      {
         R[k] = M[alto][j];
         k++;
      }
      alto++;
      for (i = alto; i <= basso; i++)
      {
         R[k] = M[i][des];
         k++;
      }
      des--;
      if (alto <= basso)
      {
         for (j = des; j >= sx; j--)
         {
            R[k] = M[basso][j];
            k++;
         }
         basso--;
      }
      if (sx <= des)
      {
         for (i = basso; i >= alto; i--)
         {
            R[k] = M[i][sx];
            k++;
         }
         sx++;
      }
   }
   for (i = 0; i < k; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", R[i]);
   }
   printf("\n");
   return 0;
}
/*@end*/
