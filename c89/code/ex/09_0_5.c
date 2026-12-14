/*@snip main*/
#include <stdio.h>
int main()
{
   int V[3];
   int i;

   for (i = 0; i < 3; i++)
      scanf("%d", &V[i]);
   if (V[1] > V[0] && V[1] > V[2])
      printf("picco\n");
   else
      printf("no\n");
   return 0;
}
/*@end*/
