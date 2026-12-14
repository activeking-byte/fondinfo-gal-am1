/*@snip main*/
#include <stdio.h>
int main()
{
   int n;

   scanf("%d", &n);
   if (n % 2 != 0)                 /* con n negativo il resto può essere -1 */
      printf("dispari\n");
   else
      printf("pari\n");
   return 0;
}
/*@end*/
