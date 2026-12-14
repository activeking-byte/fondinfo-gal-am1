/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

int main()
{
   int *V;
   int i, somma;

   V = malloc(3 * sizeof(int));
   if (V == NULL)
   {
      printf("memoria esaurita\n");
      return 0;
   }
   somma = 0;
   for (i = 0; i < 3; i++)
   {
      scanf("%d", &V[i]);
      somma = somma + V[i];
   }
   printf("%d\n", somma);
   free(V);
   V = NULL;
   return 0;
}
/*@end*/
