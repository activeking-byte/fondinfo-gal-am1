/*@snip main*/
#include <stdio.h>
int main()
{
   int a, b;

   scanf("%d%d", &a, &b);
   printf("%.2f\n", (a + b) / 2.0);   /* 2.0 rende reale la divisione */
   return 0;
}
/*@end*/
