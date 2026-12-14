/*@snip main*/
#include <stdio.h>

int MCD(int a, int b)
{
   int r;

   while (b != 0)
   {
      r = a % b;
      a = b;
      b = r;
   }
   return a;
}

int MCM(int a, int b)
{
   return a / MCD(a, b) * b;
}

int main()
{
   int a, b;

   scanf("%d %d", &a, &b);
   printf("%d\n", MCM(a, b));
   return 0;
}
/*@end*/
