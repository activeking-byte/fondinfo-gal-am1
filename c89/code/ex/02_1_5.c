/*@snip main*/
#include <stdio.h>
int main()
{
   char c;

   scanf(" %c", &c);               /* lo spazio salta gli spazi bianchi */
   printf("%c %d\n", c, c);        /* stesso valore, due formati */
   return 0;
}
/*@end*/
