/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int r, c, i, j, x, tutte, manca;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);

   scanf("%d", &x);
   tutte = 1;
   manca = 0;
   for (i = 0; i < r && tutte; i++)     /* per ogni riga... */
   {
      j = 0;                            /* ...esiste j con M[i][j] == x? (2.3) */
      while (j < c && M[i][j] != x)
         j++;
      if (j == c)
      {
         tutte = 0;
         manca = i;
      }
   }
   if (tutte)
      printf("in tutte le righe\n");
   else
      printf("manca nella riga %d\n", manca);
   return 0;
}
/*@end*/
