/*@snip main*/
#include <stdio.h>
int main()
{
   int i, c, v;

   v = 0;                             /* il numero formato da nessuna cifra */
   for (i = 0; i < 3; i++)
   {
      scanf("%d", &c);
      v = v * 10 + c;
   }
   printf("%d\n", v);
   return 0;
}
/*@end*/
