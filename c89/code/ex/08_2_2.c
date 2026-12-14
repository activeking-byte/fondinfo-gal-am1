/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, ombra, alba, tramonto;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   ombra = 0;
   alba = 0;
   for (i = 0; i < n; i++)          /* sole da sinistra */
      if (V[i] > ombra)
      {
         alba++;
         ombra = V[i];
      }
   ombra = 0;
   tramonto = 0;
   for (i = n - 1; i >= 0; i--)     /* sole da destra */
      if (V[i] > ombra)
      {
         tramonto++;
         ombra = V[i];
      }
   printf("alba: %d\ntramonto: %d\n", alba, tramonto);
   return 0;
}
/*@end*/
