/*@snip main*/
#include <stdio.h>
int main()
{
   int n, c;

   c = 0;
   scanf("%d", &n);
   while (n >= 0)
   {
      c++;
      scanf("%d", &n);
   }
   printf("dati: %d\n", c);
   return 0;
}
/*@end*/
