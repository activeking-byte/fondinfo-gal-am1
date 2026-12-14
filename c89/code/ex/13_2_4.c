/*@snip main*/
#include <stdio.h>
#define N 6

int main()
{
   int v[N];
   int i;
   int *pmax;

   for (i = 0; i < N; i++)
      scanf("%d", v + i);
   pmax = v;                       /* candidato: il primo elemento */
   for (i = 1; i < N; i++)
      if (*(v + i) > *pmax)        /* > e non >=: si tiene la prima occorrenza */
         pmax = v + i;
   printf("%d %d\n", *pmax, (int) (pmax - v));
   *pmax = 0;
   for (i = 0; i < N; i++)
   {
      if (i > 0)
         printf(" ");
      printf("%d", v[i]);
   }
   printf("\n");
   return 0;
}
/*@end*/
