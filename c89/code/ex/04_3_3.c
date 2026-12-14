/*@snip main*/
#include <stdio.h>
int main()
{
   int m, a, bis;

   scanf("%d%d", &m, &a);
   bis = (a % 4 == 0 && a % 100 != 0) || a % 400 == 0;   /* 1 o 0 */
   switch (m)
   {
      case 2:
         printf("%d\n", 28 + bis);
         break;
      case 4:
      case 6:
      case 9:
      case 11:
         printf("30\n");
         break;
      case 1:
      case 3:
      case 5:
      case 7:
      case 8:
      case 10:
      case 12:
         printf("31\n");
         break;
      default:
         printf("mese non valido\n");
   }
   return 0;
}
/*@end*/
