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
   for (i = n; i > 0; i--)          /* dall'ultimo: nessun valore viene perso */
      V[i] = V[i - 1];
   V[0] = x;
   n++;

   for (i = 0; i < n; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", V[i]);
   }
   printf("\n");
   return 0;
}
/*@end*/
