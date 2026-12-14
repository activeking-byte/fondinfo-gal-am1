#include <stdio.h>

/*@snip dato*/
int Conta(void)
{
   static int n = 0;

   n = n + 1;
   return n;
}

int main()
{
   int k, i, v;

   scanf("%d", &k);
   v = 0;
   for (i = 0; i < k; i++)
      v = Conta();
   printf("%d\n", v);
   return 0;
}
/*@end*/
