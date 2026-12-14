/*@snip main*/
#include <stdio.h>
int main()
{
   int x, L, raddoppi;

   scanf("%d%d", &x, &L);
   raddoppi = 0;
   while (x <= L)                  /* non si sa in anticipo quanti giri servono */
   {
      x = x * 2;
      raddoppi++;
   }
   printf("%d\n", raddoppi);
   return 0;
}
/*@end*/
