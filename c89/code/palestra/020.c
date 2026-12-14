/*@snip main*/
#include <stdio.h>
int main()
{
   int n, somma, pos;

   scanf("%d", &n);
   somma = 0;
   pos = 1;
   while (n > 0)
   {
      if (pos % 2 == 1)
         somma = somma + n % 10;
      n = n / 10;
      pos++;
   }
   printf("%d\n", somma);
   return 0;
}
/*@end*/
