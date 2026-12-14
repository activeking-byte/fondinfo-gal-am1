#include <stdio.h>
int Fatt(int n)
{
   int r;
   if (n <= 1)
      return 1;
   r = Fatt(n - 1);
   return n * r;
}
int main()
{
   int f;
   f = Fatt(4);
   printf("%d\n", f);
   return 0;
}
