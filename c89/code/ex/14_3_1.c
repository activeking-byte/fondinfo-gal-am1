#include <stdio.h>
#define MAXN 100

void Leggi(int V[], int n)
{
   int i;

   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
}

void Stampa(int V[], int n)
{
   int i;

   for (i = 0; i < n; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", V[i]);
   }
   printf("\n");
}

/*@snip main*/
int Compatta(int V[], int n)
{
   int i, k;

   if (n == 0)
      return 0;
   k = 1;                         /* V[0] resta sempre */
   for (i = 1; i < n; i++)
      if (V[i] != V[k - 1])       /* diverso dall'ultimo tenuto */
      {
         V[k] = V[i];
         k++;
      }
   return k;
}
/*@end*/

int main()
{
   int A[MAXN];
   int n;

   scanf("%d", &n);
   Leggi(A, n);
   n = Compatta(A, n);
   Stampa(A, n);
   return 0;
}
