/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, x;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   scanf("%d", &x);
   i = 0;
   while (i < n && V[i] != x)       /* prima il controllo dell'indice */
      i++;
   if (i < n)
      printf("trovato in posizione %d\n", i);
   else
      printf("assente\n");
   return 0;
}
/*@end*/
