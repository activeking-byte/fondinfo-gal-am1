/*@snip main*/
#include <stdio.h>
int main()
{
   int n;

   scanf("%d", &n);
   if (n < 0)
      printf("negativo\n");
   printf("fine\n");                 /* sta fuori dall'if: si esegue sempre */
   return 0;
}
/*@end*/
