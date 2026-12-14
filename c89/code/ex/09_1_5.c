/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, x, inf, sup, med, trovato;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);

   scanf("%d", &x);
   inf = 0;
   sup = n - 1;
   med = 0;
   trovato = 0;
   while (inf <= sup && !trovato)   /* se x c'e', sta in V[inf..sup] */
   {
      med = (inf + sup) / 2;
      if (V[med] == x)
         trovato = 1;
      else if (V[med] < x)
         inf = med + 1;
      else
         sup = med - 1;
   }
   if (trovato)
      printf("trovato in posizione %d\n", med);
   else
      printf("assente\n");
   return 0;
}
/*@end*/
