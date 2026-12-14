/*@snip main*/
#include <stdio.h>
int main()
{
   int s, m, minimo;

   scanf("%d", &s);
   minimo = s;
   scanf("%d", &m);
   while (m != 0)
   {
      s = s + m;
      if (s < minimo)
         minimo = s;
      scanf("%d", &m);
   }
   printf("%d\n", minimo);
   return 0;
}
/*@end*/
