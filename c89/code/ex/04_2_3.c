/*@snip main*/
#include <stdio.h>
int main()
{
   int a, b;

   scanf("%d%d", &a, &b);
   if (b != 0 && a % b == 0)       /* con b == 0 il resto non viene calcolato */
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
/*@end*/
