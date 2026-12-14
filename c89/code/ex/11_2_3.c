/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int r, c, i, j, x, k;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);

   scanf("%d", &x);
   k = 0;                           /* righe trovate */
   for (i = 0; i < r; i++)
   {
      j = 0;                        /* ricerca di x nella riga i */
      while (j < c && M[i][j] != x)
         j++;
      if (j < c)
      {
         if (k == 0)
            printf("righe:");
         printf(" %d", i);
         k++;
      }
   }
   if (k == 0)
      printf("nessuna riga");
   printf("\n");
   return 0;
}
/*@end*/
