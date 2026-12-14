#include <stdio.h>
#define MAXN 100

/*@snip main*/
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
/*@end*/

int main()
{
   int A[MAXN];
   int n;

   scanf("%d", &n);
   Leggi(A, n);
   Stampa(A, n);
   return 0;
}
