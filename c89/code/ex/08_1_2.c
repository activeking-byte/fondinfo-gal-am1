/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, somma;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   somma = 0;
   for (i = 0; i < n; i = i + 2)     /* solo gli indici 0, 2, 4, ... */
      somma = somma + V[i];
   printf("%d\n", somma);
   return 0;
}
/*@end*/
