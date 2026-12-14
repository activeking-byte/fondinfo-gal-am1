/*@snip main*/
#include <stdio.h>
int main()
{
   int n, p, i;

   scanf("%d", &n);
   p = 128;
   for (i = 0; i < 8; i++)
   {
      printf("%d", n / p % 2);
      p = p / 2;
   }
   printf("\n");
   return 0;
}
/*@end*/
