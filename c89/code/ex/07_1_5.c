/*@snip main*/
#include <stdio.h>
int main()
{
   int c, v;

   v = 0;                          /* nessuna cifra: valore 0 */
   scanf("%d", &c);
   while (c >= 0)
   {
      v = v * 10 + c;              /* le cifre gia' lette salgono di un posto */
      scanf("%d", &c);
   }
   printf("%d\n", v);
   return 0;
}
/*@end*/
