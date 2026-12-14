/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, ombra;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   ombra = 0;                       /* nessun edificio visto */
   for (i = 0; i < n; i++)
      if (V[i] > ombra)
      {
         if (i > 0)                 /* il grattacielo 0 e' sempre il primo stampato */
            printf(" ");
         printf("%d", i);
         ombra = V[i];
      }
   printf("\n");
   return 0;
}
/*@end*/
