/*@snip main*/
#include <stdio.h>
#define DIM 100
int main()
{
   int V[DIM];
   int n, i, j, x;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);

   for (i = 1; i < n; i++)          /* V[0..i-1] e' ordinato */
   {
      x = V[i];                     /* salvato: lo spostamento sovrascrive V[i] */
      j = i - 1;
      while (j >= 0 && V[j] > x)    /* 2.2 con n = i */
      {
         V[j + 1] = V[j];
         j--;
      }
      V[j + 1] = x;
   }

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
