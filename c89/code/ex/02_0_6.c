/*@snip main*/
#include <stdio.h>
int main()
{
   int n;

   scanf("%d", &n);
   printf("%.2f\n", n / 2.0);        /* 2.0 è reale: la divisione non è intera */
   return 0;
}
/*@end*/
