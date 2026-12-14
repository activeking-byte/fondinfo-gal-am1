/*@snip main*/
#include <stdio.h>
#define MAX 10
int main()
{
   int M[MAX][MAX];
   int r, c, i, k, j, h, presente, tutti, trovato, ri, rk;

   scanf("%d%d", &r, &c);
   for (i = 0; i < r; i++)
      for (j = 0; j < c; j++)
         scanf("%d", &M[i][j]);

   trovato = 0;
   ri = 0;
   rk = 0;
   for (i = 0; i < r && !trovato; i++)             /* riga candidata i... */
      for (k = 0; k < r && !trovato; k++)          /* ...contenuta nella riga k? */
         if (k != i)
         {
            tutti = 1;
            for (j = 0; j < c && tutti; j++)       /* per ogni elemento M[i][j]... */
            {
               presente = 0;
               for (h = 0; h < c && !presente; h++)   /* ...esiste nella riga k? */
                  if (M[k][h] == M[i][j])
                     presente = 1;
               if (!presente)
                  tutti = 0;
            }
            if (tutti)
            {
               trovato = 1;
               ri = i;
               rk = k;
            }
         }
   if (trovato)
      printf("riga %d contenuta nella riga %d\n", ri, rk);
   else
      printf("nessuna riga contenuta in un'altra\n");
   return 0;
}
/*@end*/
