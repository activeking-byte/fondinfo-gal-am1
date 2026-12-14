#include <stdio.h>

/*@snip main*/
void Asterischi(int n)
{
   int i;

   for (i = 0; i < n; i++)
      printf("*");
   printf("\n");
}
/*@end*/

int main()
{
   int n;

   scanf("%d", &n);
   Asterischi(n);
   return 0;
}
