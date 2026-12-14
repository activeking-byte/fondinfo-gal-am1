/*@snip main*/
#include <stdio.h>

int Esiste(int V[], int n, int s)
{
   if (n == 0)
      return s == 0;
   return Esiste(V, n - 1, s) || Esiste(V, n - 1, s - V[n - 1]);
}

int main()
{
   int V[20], n, i, s;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", &V[i]);
   scanf("%d", &s);
   if (Esiste(V, n, s))
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
/*@end*/
