/*@snip main*/
#include <stdio.h>
#define MAXN 20

void Scambia(int *p, int *q)
{
   int aux;

   aux = *p;
   *p = *q;
   *q = aux;
}

int main()
{
   int v[MAXN];
   int n, i;
   int *p, *q;

   scanf("%d", &n);
   for (i = 0; i < n; i++)
      scanf("%d", v + i);
   p = v;                  /* primo elemento */
   q = v + n - 1;          /* ultimo elemento */
   while (p < q)
   {
      Scambia(p, q);
      p++;
      q--;
   }
   for (i = 0; i < n; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", v[i]);
   }
   printf("\n");
   return 0;
}
/*@end*/
