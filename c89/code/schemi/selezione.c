/* Schema: ordinamento per selezione (lezione 9). */
#include <stdio.h>
#define DIM 100

/*@snip main*/
int main()
{
   int V[DIM], n, i, j, imin, t;
   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   for (i = 0; i < n - 1; i++) {   /* V[0..i-1] ordinato e definitivo */
      imin = i;
      for (j = i + 1; j < n; j++)
         if (V[j] < V[imin])
            imin = j;
      t = V[i];                    /* il minimo del resto va in posizione i */
      V[i] = V[imin];
      V[imin] = t;
   }
   for (i = 0; i < n; i++)
      printf("%d ", V[i]);
   printf("\n");
   return 0;
}
/*@end*/
