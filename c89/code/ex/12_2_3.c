/*@snip main*/
#include <stdio.h>

void Asterischi(int n)
{
   int i;

   for (i = 0; i < n; i++)
      printf("*");
   printf("\n");
}

int main()
{
   int n, r;

   scanf("%d", &n);
   for (r = 1; r <= n; r++)
      Asterischi(r);
   return 0;
}
/*@end*/
