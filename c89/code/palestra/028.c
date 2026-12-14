/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM], n, i, j, s, trovato, ri, rj;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   scanf("%d", &s);
   trovato = 0;
   ri = 0;
   rj = 0;
   for (i = 0; i < n && !trovato; i++)
      for (j = i + 1; j < n && !trovato; j++)
         if (V[i] + V[j] == s)
         {
            trovato = 1;
            ri = i;
            rj = j;
         }
   if (trovato)
      printf("%d %d\n", ri, rj);
   else
      printf("nessuna\n");
   return 0;
}
/*@end*/
