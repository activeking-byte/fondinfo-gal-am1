/*@snip main*/
#include <stdio.h>
int main()
{
   int S, n, somma;

   scanf("%d", &S);
   n = 0;
   somma = 0;
   while (somma < S)
   {
      n++;
      somma = somma + n;
   }
   printf("%d\n", n);
   return 0;
}
/*@end*/
