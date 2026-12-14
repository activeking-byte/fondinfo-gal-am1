/*@snip dato*/
#include <stdio.h>

int Doppio(int n)
{
   int r;

   printf("entro %d\n", n);
   if (n == 0)
      r = 0;
   else
      r = 2 + Doppio(n - 1);
   printf("esco %d con %d\n", n, r);
   return r;
}

int main()
{
   int n;

   scanf("%d", &n);
   printf("%d\n", Doppio(n));
   return 0;
}
/*@end*/
