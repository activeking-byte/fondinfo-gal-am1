/*@snip main*/
#include <stdio.h>
int main()
{
   int x;

   scanf("%d", &x);
   if (x > 0)
      printf("positivo\n");
   else if (x < 0)
      printf("negativo\n");
   else                            /* né positivo né negativo */
      printf("zero\n");
   return 0;
}
/*@end*/
