#include <stdio.h>
#define MAXN 100

void Leggi(int V[], int n)
{
   int i;

   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
}

/*@snip main*/
void ContaSegni(int V[], int n, int *ppos, int *pneg)
{
   int i;

   *ppos = 0;
   *pneg = 0;
   for (i = 0; i < n; i++)
      if (V[i] > 0)
         (*ppos)++;
      else if (V[i] < 0)
         (*pneg)++;
}
/*@end*/

int main()
{
   int A[MAXN];
   int n, pos, neg;

   scanf("%d", &n);
   Leggi(A, n);
   ContaSegni(A, n, &pos, &neg);
   printf("%d %d\n", pos, neg);
   return 0;
}
