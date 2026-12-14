/*@snip main*/
#include <stdio.h>
int main()
{
   float prezzo, totale;
   int q;

   scanf("%f %d", &prezzo, &q);
   totale = prezzo * q;
   printf("%.2f\n", totale);
   return 0;
}
/*@end*/
