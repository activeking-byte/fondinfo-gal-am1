/*@snip main*/
#include <stdio.h>

typedef enum { lun, mar, mer, gio, ven, sab, dom } Giorno;

int main()
{
   Giorno g;
   int k;

   scanf("%d", &k);
   g = k;                  /* lun vale 0, mar 1, ..., dom 6 */
   if (g == sab || g == dom)
      printf("fine settimana\n");
   else
      printf("feriale\n");
   return 0;
}
/*@end*/
