/*@snip main*/
#include <stdio.h>
int main()
{
   double euro;
   int r;

   scanf("%lf", &euro);
   r = (int) (euro * 100 + 0.5);   /* 0.29 * 100 vale 28.999... */
   printf("%d centesimi:", r);
   printf(" 200x%d", r / 200);
   r = r % 200;                    /* r: centesimi ancora da dare */
   printf(" 100x%d", r / 100);
   r = r % 100;
   printf(" 50x%d", r / 50);
   r = r % 50;
   printf(" 20x%d", r / 20);
   r = r % 20;
   printf(" 10x%d", r / 10);
   r = r % 10;
   printf(" 5x%d", r / 5);
   r = r % 5;
   printf(" 2x%d", r / 2);
   r = r % 2;
   printf(" 1x%d\n", r);
   return 0;
}
/*@end*/
