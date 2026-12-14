/*@snip main*/
#include <stdio.h>
#define CAP 6
int main()
{
   int n, scatole, liberi;

   scanf("%d", &n);                /* n >= 0 */
   scatole = (n + CAP - 1) / CAP;  /* divisione arrotondata per eccesso */
   liberi = scatole * CAP - n;
   printf("scatole %d liberi %d\n", scatole, liberi);
   return 0;
}
/*@end*/
