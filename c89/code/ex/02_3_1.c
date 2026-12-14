/*@snip main*/
#include <stdio.h>
#define LETTERE 26
int main()
{
   char c;
   int k, pos;

   scanf(" %c%d", &c, &k);         /* c minuscola, 0 <= k <= 25 */
   pos = (c - 'a' + k) % LETTERE;  /* posizione 0..25 dopo lo spostamento */
   printf("%c\n", pos + 'a');
   return 0;
}
/*@end*/
