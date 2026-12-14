/* Schema: inserimento con spostamento (lezione 9). Inserisce x in un array crescente. */
#include <stdio.h>
#define DIM 100

/*@snip main*/
int main()
{
   int V[DIM], n, i, x;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   scanf("%d", &x);
   i = n - 1;
   while (i >= 0 && V[i] > x) {    /* da destra: ogni spostamento libera la cella a sinistra */
      V[i + 1] = V[i];
      i--;
   }
   V[i + 1] = x;
   n++;
   for (i = 0; i < n; i++)
      printf("%d ", V[i]);
   printf("\n");
   return 0;
}
/*@end*/
