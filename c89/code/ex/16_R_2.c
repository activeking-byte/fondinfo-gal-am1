#include <stdio.h>
#define MAXN 50

/*@snip main*/
/* Ordina in modo crescente V[0..n-1]; restituisce il numero di scambi fatti */
int Ordina(int V[], int n)
{
   int i, m, t, scambi;

   if (n <= 1)
      return 0;                  /* zero o un elemento: gia' ordinato */
   m = 0;                        /* posizione del massimo di V[0..n-1] */
   for (i = 1; i < n; i++)
      if (V[i] > V[m])
         m = i;
   scambi = 0;
   if (m != n - 1)               /* il massimo va nell'ultima posizione */
   {
      t = V[m];
      V[m] = V[n - 1];
      V[n - 1] = t;
      scambi = 1;
   }
   return scambi + Ordina(V, n - 1);
}
/*@end*/

int main()
{
   int V[MAXN], n, i, s;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   s = Ordina(V, n);
   if (n == 0)
      printf("vuoto\n");
   else
   {
      for (i = 0; i < n; i++)
      {
         if (i > 0)
            printf(" ");
         printf("%d", V[i]);
      }
      printf("\n");
   }
   printf("scambi: %d\n", s);
   return 0;
}
