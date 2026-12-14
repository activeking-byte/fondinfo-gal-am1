#include <stdio.h>
#define MAXN 100

void Leggi(int V[], int n)
{
   int i;

   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
}

/*@snip main*/
int Somma(int V[], int n)
{
   int i, s;

   s = 0;
   for (i = 0; i < n; i++)
      s = s + V[i];
   return s;
}
/*@end*/

int main()
{
   int A[MAXN];
   int n;

   scanf("%d", &n);
   Leggi(A, n);
   printf("%d\n", Somma(A, n));
   return 0;
}
