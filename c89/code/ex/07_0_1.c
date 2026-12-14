/*@snip main*/
#include <stdio.h>
int main()
{
   int n;

   scanf("%d", &n);
   while (n > 0)
   {
      printf("%d\n", n);
      n = n / 10;                     /* toglie l'ultima cifra */
   }
   return 0;
}
/*@end*/
