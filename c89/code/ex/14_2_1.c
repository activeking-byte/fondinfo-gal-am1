#include <stdio.h>
#define MAXN 100

void Leggi(int V[], int n)
{
   int i;

   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
}

int Somma(int V[], int n)
{
   int i, s;

   s = 0;
   for (i = 0; i < n; i++)
      s = s + V[i];
   return s;
}

/*@snip main*/
float Media(int V[], int n)
{
   return (float) Somma(V, n) / n;    /* il cast evita la divisione intera */
}

int ContaMaggiori(int V[], int n, float soglia)
{
   int i, k;

   k = 0;
   for (i = 0; i < n; i++)
      if (V[i] > soglia)
         k++;
   return k;
}
/*@end*/

int main()
{
   int A[MAXN];
   int n;
   float m;

   scanf("%d", &n);
   Leggi(A, n);
   m = Media(A, n);
   printf("%.2f %d\n", m, ContaMaggiori(A, n, m));
   return 0;
}
