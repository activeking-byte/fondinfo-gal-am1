/*@snip main*/
#include <stdio.h>

int main()
{
   int x;
   int *p;

   p = &x;
   scanf("%d", p);      /* p contiene gia' l'indirizzo di x: niente & */
   *p = *p * 2;         /* legge x, lo raddoppia, lo riscrive in x */
   printf("%d\n", x);
   return 0;
}
/*@end*/
