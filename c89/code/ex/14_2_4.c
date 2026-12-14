#include <stdio.h>
#define MAXN 100

void Leggi(int V[], int n)
{
   int i;

   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
}

/*@snip main*/
int Cerca(int V[], int n, int x, int *pprima, int *pultima)
{
   int i, trovato;

   trovato = 0;
   for (i = 0; i < n; i++)
      if (V[i] == x)
      {
         if (!trovato)
         {
            *pprima = i;       /* si scrive solo alla prima occorrenza */
            trovato = 1;
         }
         *pultima = i;         /* si sovrascrive a ogni occorrenza */
      }
   return trovato;
}
/*@end*/

int main()
{
   int A[MAXN];
   int n, x, prima, ultima;

   scanf("%d", &n);
   Leggi(A, n);
   scanf("%d", &x);
   if (Cerca(A, n, x, &prima, &ultima))
      printf("%d %d\n", prima, ultima);
   else
      printf("assente\n");
   return 0;
}
