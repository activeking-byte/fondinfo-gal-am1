/*@snip main*/
#include <stdio.h>
int main()
{
   int n, cifra, max;

   scanf("%d", &n);
   max = 0;
   while (n > 0)
   {
      cifra = n % 10;
      if (cifra > max)
         max = cifra;
      n = n / 10;
   }
   printf("%d\n", max);
   return 0;
}
/*@end*/
