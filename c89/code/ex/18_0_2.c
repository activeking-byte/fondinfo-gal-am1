/*@snip main*/
#include <stdio.h>
#include <stdlib.h>

int main()
{
   int *p;
   int x;

   p = malloc(sizeof(int));
   if (p == NULL)
   {
      printf("memoria esaurita\n");
      return 0;
   }
   scanf("%d", &x);
   *p = x + 1;
   printf("%d\n", *p);
   free(p);
   p = NULL;
   return 0;
}
/*@end*/
