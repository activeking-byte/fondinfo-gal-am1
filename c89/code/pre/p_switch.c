/*@snip main*/
#include <stdio.h>
int main()
{
   int scelta;
   scanf("%d", &scelta);
   switch (scelta)
   {
      case 1:
         printf("uno\n");
         break;            /* senza break si "cade" nel caso successivo */
      case 2:
      case 3:
         printf("due o tre\n");
         break;
      default:
         printf("altro\n");
   }
   return 0;
}
/*@end*/
