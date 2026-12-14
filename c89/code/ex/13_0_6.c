/*@snip main*/
#include <stdio.h>
int main()
{
   int V[5];
   int i, k;

   for (i = 0; i < 5; i++)
      scanf("%d", &V[i]);
   scanf("%d", &k);
   printf("%d\n", *(V + k));
   return 0;
}
/*@end*/
