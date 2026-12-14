/*@snip main*/
#include <stdio.h>
#define N 5

int main()
{
   int v[N];
   int i;

   for (i = 0; i < N; i++)
      scanf("%d", v + i);          /* v + i e' &v[i] */
   for (i = N - 1; i >= 0; i--)
   {
      printf("%d", *(v + i));      /* *(v + i) e' v[i] */
      if (i > 0)
         printf(" ");
   }
   printf("\n");
   return 0;
}
/*@end*/
