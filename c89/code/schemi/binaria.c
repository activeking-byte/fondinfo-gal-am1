/* Schema: ricerca binaria (lezione 9). Array crescente. */
#include <stdio.h>
#define DIM 100

/*@snip main*/
int main()
{
   int V[DIM], n, i, x, inf, sup, med, trovato;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   scanf("%d", &x);
   inf = 0;
   sup = n - 1;                 /* x, se c'e', sta tra inf e sup */
   trovato = 0;
   while (inf <= sup && !trovato) {
      med = (inf + sup) / 2;
      if (V[med] == x)
         trovato = 1;
      else if (V[med] < x)
         inf = med + 1;         /* scarta la meta' sinistra, med compreso */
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
