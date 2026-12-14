/*@snip main*/
#include <stdio.h>
#define N 6
int main()
{
   int V[N] = {1, 3, 7, 5, 2, 0};
   int i;

   i = 0;
   while (i + 1 < N && V[i] < V[i + 1])     /* salita */
      i++;
   if (i == 0 || i == N - 1)
      printf("0\n");                         /* manca la salita o la discesa */
   else
   {
      while (i + 1 < N && V[i] > V[i + 1])  /* discesa */
         i++;
      printf("%d\n", i == N - 1);            /* arrivati in fondo scendendo? */
   }
   return 0;
}
/*@end*/
