#include <stdio.h>
#define DIM 8
int main()
{
   int V[DIM] = {1, 3, 4, 8, 11, 15, 20, 21};
   int x, inf, sup, med, trovato;
   scanf("%d", &x);
   inf = 0;
   sup = DIM - 1;
   trovato = 0;
   while (inf <= sup && !trovato)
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
      printf("trovato in %d\n", med);
   else
      printf("assente\n");
   return 0;
}
