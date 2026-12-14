/*@snip main*/
#include <stdio.h>
int main()
{
   int n, m, rov;

   scanf("%d", &n);
   m = n;
   rov = 0;
   while (m > 0)
   {
      rov = rov * 10 + m % 10;
      m = m / 10;
   }
   if (rov == n)
      printf("si\n");
   else
      printf("no\n");
   return 0;
}
/*@end*/
