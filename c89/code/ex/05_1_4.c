/*@snip main*/
#include <stdio.h>
int main()
{
   int k;

   do                              /* almeno una lettura serve comunque */
      scanf("%d", &k);
   while (k < 1 || k > 10);
   printf("letto %d\n", k);
   return 0;
}
/*@end*/
